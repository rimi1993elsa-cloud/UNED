#pragma once

#include "uned/coupling.hpp"
#include "uned/dynamics.hpp"
#include "uned/zero_state.hpp"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <stdexcept>
#include <type_traits>
#include <vector>

namespace uned {

/**
 * @brief Konfigurierbare Parameter fuer lokale Plastizitaet und Homoeostase (Stufe 02).
 *        Alle Parameter sind frei skalierbar und nicht an feste Zahlen gebunden.
 */
template <typename T = double>
struct PlasticityParams {
    T learning_rate = static_cast<T>(0.1);     // eta: Anpassungsgeschwindigkeit
    T homeostasis_rate = static_cast<T>(0.2);  // gamma: Rueckfuehrung zum Basisgewicht
    T min_weight = static_cast<T>(0.05);       // K_min >= 0: Untere Schranke
    T max_weight = static_cast<T>(5.0);        // K_max >= K_min: Obere Schranke
    T damping = static_cast<T>(0.0);           // mu >= 0: Gleichmaessige Daempfung
};

/**
 * @brief Engine fuer lokale Resonanz-Plastizitaet, Homoeostase und Emergenz-Messung.
 *        Bewahrt strukturelle Symmetrie (K_ij = K_ji) und Netto-Balance (B(t) = 0)
 *        waehrend der Selbstorganisation.
 */
template <typename T = double>
class AdaptiveEngine {
    static_assert(std::is_floating_point<T>::value,
                  "uned::AdaptiveEngine erfordert einen Gleitkommatyp.");

public:
    /// Aktualisiert alle Verbindungen rein lokal anhand der Korrelation ihrer Endpunkte:
    /// dK/dt = eta * (tanh(x_a * x_b) - gamma * (K - K_base)), begrenzt auf [K_min, K_max].
    /// Gibt die Summe der absoluten Gewichtsaenderungen zurueck.
    static T adapt_couplings(const Field<T>& field,
                             CouplingGraph<T>& graph,
                             const PlasticityParams<T>& params,
                             T dt) {
        if (field.size() != graph.size()) {
            throw std::invalid_argument("Dimension von Field und CouplingGraph stimmt nicht ueberein.");
        }
        if (params.min_weight < static_cast<T>(0) || params.max_weight < params.min_weight) {
            throw std::invalid_argument("Ungueltige Gewichtsschranken [min_weight, max_weight].");
        }

        const T* x = field.data_x();
        const std::size_t m = graph.edge_count();
        T total_delta = static_cast<T>(0);

        for (std::size_t idx = 0; idx < m; ++idx) {
            const auto& e = graph.edges()[idx];
            const T local_resonance = std::tanh(x[e.a] * x[e.b]);
            const T homeostasis = params.homeostasis_rate * (e.weight - e.base_weight);
            const T dk = params.learning_rate * (local_resonance - homeostasis) * dt;

            T next_w = e.weight + dk;
            next_w = std::max(params.min_weight, std::min(params.max_weight, next_w));

            total_delta += std::abs(next_w - e.weight);
            graph.set_edge_weight(idx, next_w);
        }
        return total_delta;
    }

    /// Fuehrt einen vollstaendigen adaptiven Zeitschritt aus:
    /// 1. Gleichmaessiger Daempfungs-Halbschritt (falls mu > 0)
    /// 2. Symplektischer Velocity-Verlet-Schritt (Stufe 01)
    /// 3. Gleichmaessiger Daempfungs-Halbschritt (Strang-Splitting, 2. Ordnung)
    /// 4. Lokale Plastizitaet (Stufe 02)
    static T step_adaptive(Field<T>& field,
                           CouplingGraph<T>& graph,
                           const PlasticityParams<T>& params,
                           T dt,
                           std::vector<T>& scratch_acc) {
        if (params.damping < static_cast<T>(0)) {
            throw std::invalid_argument("Daempfung mu muss >= 0 sein.");
        }

        const bool has_damping = (params.damping > static_cast<T>(0));
        const T damp_factor = has_damping
            ? std::exp(static_cast<T>(-0.5) * params.damping * dt)
            : static_cast<T>(1);

        if (has_damping) {
            T* v = field.data_v();
            for (std::size_t i = 0; i < field.size(); ++i) {
                v[i] *= damp_factor;
            }
        }

        ResonanceEngine<T>::step(field, graph, dt, scratch_acc);

        if (has_damping) {
            T* v = field.data_v();
            for (std::size_t i = 0; i < field.size(); ++i) {
                v[i] *= damp_factor;
            }
        }

        return adapt_couplings(field, graph, params, dt);
    }

    /// Mittleres Kopplungsgewicht im gesamten Graphen.
    static T mean_coupling(const CouplingGraph<T>& graph) noexcept {
        const std::size_t m = graph.edge_count();
        if (m == 0) return static_cast<T>(0);
        T sum = static_cast<T>(0);
        for (const auto& e : graph.edges()) {
            sum += e.weight;
        }
        return sum / static_cast<T>(m);
    }

    /// Strukturelle Varianz Var(K): Misst die Ausdifferenzierung (Emergenz) der Topologie.
    /// Im homogenen Ausgangszustand exakt 0.
    static T coupling_variance(const CouplingGraph<T>& graph) noexcept {
        const std::size_t m = graph.edge_count();
        if (m == 0) return static_cast<T>(0);
        const T mean = mean_coupling(graph);
        T sq_sum = static_cast<T>(0);
        for (const auto& e : graph.edges()) {
            const T d = e.weight - mean;
            sq_sum += d * d;
        }
        return sq_sum / static_cast<T>(m);
    }

    /// Mittlere lokale Phasen-Kohaerenz ueber alle Kanten in [-1, +1].
    static T phase_coherence(const Field<T>& field, const CouplingGraph<T>& graph) noexcept {
        const std::size_t m = graph.edge_count();
        if (m == 0) return static_cast<T>(0);
        const T* x = field.data_x();
        T sum = static_cast<T>(0);
        for (const auto& e : graph.edges()) {
            sum += std::tanh(x[e.a] * x[e.b]);
        }
        return sum / static_cast<T>(m);
    }
};

} // namespace uned
