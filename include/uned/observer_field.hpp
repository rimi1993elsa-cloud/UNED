#pragma once

#include "uned/coupling.hpp"
#include "uned/plasticity.hpp"
#include "uned/zero_state.hpp"
#include <cmath>
#include <cstddef>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

namespace uned {

/**
 * @brief Schnittstelle zwischen einem Umwelt-Teilsystem und einem Beobachter-Teilsystem (Stufe 06).
 *        Definiert Grenzflaechen-Paare (env_node, obs_node), ueber die Information fliesst.
 */
struct ObserverBoundary {
    std::vector<std::pair<std::size_t, std::size_t>> pairs;
};

/**
 * @brief Informations-, Entropie- und Kognitions-Engine fuer gekoppelte Teilsysteme (Stufe 06).
 *        Berechnet Shannon-Entropie, Vorhersagefehler (Ueberraschung), Resonanz-Korrelation
 *        und strukturelles Gedaechtnis rein lokal und hardware-agnostisch.
 */
template <typename T = double>
class ObserverEngine {
    static_assert(std::is_floating_point<T>::value,
                  "uned::ObserverEngine erfordert einen Gleitkommatyp.");

public:
    /// Berechnet die lokale Knotenenergie e_i = 0.5 * (v_i^2 + (omega_i * x_i)^2) pro Knoten.
    static std::vector<T> local_energies(const Field<T>& field) {
        const std::size_t n = field.size();
        const T* x = field.data_x();
        const T* v = field.data_v();
        const T* w = field.data_omega();
        std::vector<T> e(n, static_cast<T>(0));
        for (std::size_t i = 0; i < n; ++i) {
            const T wx = w[i] * x[i];
            e[i] = static_cast<T>(0.5) * (v[i] * v[i] + wx * wx);
        }
        return e;
    }

    /// Berechnet die Shannon-Entropie H(p) = -sum p_i ln(p_i) einer nicht-negativen Energieverteilung.
    static T shannon_entropy(const std::vector<T>& energies) noexcept {
        T total = static_cast<T>(0);
        for (T e : energies) {
            if (e > static_cast<T>(0)) total += e;
        }
        if (total <= static_cast<T>(0)) return static_cast<T>(0);

        T h = static_cast<T>(0);
        for (T e : energies) {
            if (e > static_cast<T>(0)) {
                const T p = e / total;
                h -= p * std::log(p);
            }
        }
        return h;
    }

    /// Normierte Shannon-Entropie H_norm = H(p) / ln(N) in [0, 1].
    /// 0 = vollstaendig lokalisiert, 1 = maximal gleichverteilt.
    static T normalized_entropy(const std::vector<T>& energies) noexcept {
        const std::size_t n = energies.size();
        if (n <= 1) return static_cast<T>(0);
        const T max_h = std::log(static_cast<T>(n));
        if (max_h <= static_cast<T>(0)) return static_cast<T>(0);
        const T h = shannon_entropy(energies);
        const T ratio = h / max_h;
        if (ratio < static_cast<T>(0)) return static_cast<T>(0);
        if (ratio > static_cast<T>(1)) return static_cast<T>(1);
        return ratio;
    }

    /// Berechnet den mittleren quadratischen Vorhersagefehler (Ueberraschung) an der Schnittstelle:
    /// eps = (1 / |B|) * sum_{(e, o) in B} (x_e - x_o)^2.
    static T boundary_prediction_error(const Field<T>& env,
                                       const Field<T>& obs,
                                       const ObserverBoundary& boundary) {
        if (boundary.pairs.empty()) return static_cast<T>(0);
        const T* xe = env.data_x();
        const T* xo = obs.data_x();
        T sum_sq = static_cast<T>(0);

        for (const auto& p : boundary.pairs) {
            if (p.first >= env.size() || p.second >= obs.size()) {
                throw std::out_of_range("Grenzflaechen-Index ausserhalb der Teilsystem-Dimension.");
            }
            const T diff = xe[p.first] - xo[p.second];
            sum_sq += diff * diff;
        }
        return sum_sq / static_cast<T>(boundary.pairs.size());
    }

    /// Berechnet die Kosinus-Aehnlichkeit (Resonanz-Korrelation) in [-1, +1] zwischen den
    /// gekoppelten Grenzflaechen-Zustaenden von Umwelt und Beobachter.
    static T boundary_correlation(const Field<T>& env,
                                  const Field<T>& obs,
                                  const ObserverBoundary& boundary) {
        if (boundary.pairs.empty()) return static_cast<T>(0);
        const T* xe = env.data_x();
        const T* xo = obs.data_x();
        T dot = static_cast<T>(0);
        T norm_e = static_cast<T>(0);
        T norm_o = static_cast<T>(0);

        for (const auto& p : boundary.pairs) {
            if (p.first >= env.size() || p.second >= obs.size()) {
                throw std::out_of_range("Grenzflaechen-Index ausserhalb der Teilsystem-Dimension.");
            }
            const T ve = xe[p.first];
            const T vo = xo[p.second];
            dot += ve * vo;
            norm_e += ve * ve;
            norm_o += vo * vo;
        }
        const T denom = std::sqrt(norm_e * norm_o);
        if (denom <= static_cast<T>(1e-15)) return static_cast<T>(0);
        return dot / denom;
    }

    /// Fuehrt einen Wahrnehmungs- und Lern-Schritt fuer den Beobachter aus:
    /// Der Beobachter empfaengt ueber die Schnittstelle eine lokale Kopplungskraft
    /// F_sens = sensory_gain * (x_env - x_obs), aktualisiert sein inneres Resonanzfeld
    /// (mit Daempfung fuer stabile Konvergenz) und passt seine internen Verbindungen lokal an.
    static void step_observer_perception(const Field<T>& env,
                                         Field<T>& obs,
                                         CouplingGraph<T>& obs_graph,
                                         const ObserverBoundary& boundary,
                                         T sensory_gain,
                                         const PlasticityParams<T>& plasticity,
                                         T dt,
                                         std::vector<T>& scratch_acc) {
        if (obs.size() != obs_graph.size()) {
            throw std::invalid_argument("Beobachter-Feld und -Graph haben unterschiedliche Dimensionen.");
        }
        if (sensory_gain < static_cast<T>(0)) {
            throw std::invalid_argument("sensory_gain muss >= 0 sein.");
        }

        const std::size_t n = obs.size();
        T* xo = obs.data_x();
        T* vo = obs.data_v();
        const T* xe = env.data_x();
        const T half_dt = static_cast<T>(0.5) * dt;
        const T damp_factor = (plasticity.damping > static_cast<T>(0))
            ? std::exp(static_cast<T>(-0.5) * plasticity.damping * dt)
            : static_cast<T>(1);

        // 1. Daempfungs-Halbschritt
        if (plasticity.damping > static_cast<T>(0)) {
            for (std::size_t i = 0; i < n; ++i) vo[i] *= damp_factor;
        }

        // 2. Interne + sensorische Beschleunigung a(t)
        ResonanceEngine<T>::compute_accelerations(obs, obs_graph, scratch_acc);
        for (const auto& p : boundary.pairs) {
            if (p.first >= env.size() || p.second >= n) {
                throw std::out_of_range("Grenzflaechen-Index ausserhalb der Teilsystem-Dimension.");
            }
            scratch_acc[p.second] += sensory_gain * (xe[p.first] - xo[p.second]);
        }

        // 3. Velocity-Verlet Halbschritt v & Vollschritt x
        for (std::size_t i = 0; i < n; ++i) {
            vo[i] += half_dt * scratch_acc[i];
            xo[i] += dt * vo[i];
        }

        // 4. Neue Beschleunigung a(t + dt)
        ResonanceEngine<T>::compute_accelerations(obs, obs_graph, scratch_acc);
        for (const auto& p : boundary.pairs) {
            scratch_acc[p.second] += sensory_gain * (xe[p.first] - xo[p.second]);
        }

        // 5. Zweiter Halbschritt v & zweiter Daempfungs-Halbschritt
        for (std::size_t i = 0; i < n; ++i) {
            vo[i] += half_dt * scratch_acc[i];
            if (plasticity.damping > static_cast<T>(0)) {
                vo[i] *= damp_factor;
            }
        }

        // 6. Lokale Plastizitaet im Beobachter-Netz (strukturelles Gedaechtnis)
        AdaptiveEngine<T>::adapt_couplings(obs, obs_graph, plasticity, dt);
    }

    /// Misst die Staerke der strukturellen Gedaechtnisspur im Beobachter-Graphen:
    /// L2-Abstand ||K_obs(t) - K_obs_base||_2. Im ungepraegten Zustand exakt 0.
    static T memory_imprint_norm(const CouplingGraph<T>& obs_graph) noexcept {
        T sq_sum = static_cast<T>(0);
        for (const auto& e : obs_graph.edges()) {
            const T d = e.weight - e.base_weight;
            sq_sum += d * d;
        }
        return std::sqrt(sq_sum);
    }
};

} // namespace uned
