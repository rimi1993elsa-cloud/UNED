#pragma once

#include "uned/coupling.hpp"
#include "uned/zero_state.hpp"
#include <cmath>
#include <cstddef>
#include <stdexcept>
#include <type_traits>
#include <vector>

namespace uned {

/**
 * @brief Nichtlineare Feld-Engine fuer lokalisierte Teilchen (Sine-Gordon-Solitonen),
 *        topologische Ladung, Energiedichte, Lokalisierung (IPR) und diskrete Moden (Stufe 05).
 */
template <typename T = double>
class NonlinearFieldEngine {
    static_assert(std::is_floating_point<T>::value,
                  "uned::NonlinearFieldEngine erfordert einen Gleitkommatyp.");

public:
    static constexpr T pi() noexcept {
        return static_cast<T>(3.14159265358979323846264338327950288L);
    }

    /// Initialisiert ein bewegtes Sine-Gordon-Soliton (Kink mit polarity=+1 oder Anti-Kink=-1)
    /// auf einer 1D-Kette mit Kopplung K (emergente Grenzgeschwindigkeit c = sqrt(K)).
    /// Erfordert |velocity| < sqrt(K).
    static void init_sine_gordon_kink(Field<T>& field,
                                      T coupling_k,
                                      T mass_param,
                                      T center_index,
                                      T velocity,
                                      int polarity = 1) {
        if (coupling_k <= static_cast<T>(0) || mass_param <= static_cast<T>(0)) {
            throw std::invalid_argument("coupling_k und mass_param muessen > 0 sein.");
        }
        const T c = std::sqrt(coupling_k);
        if (std::abs(velocity) >= c) {
            throw std::invalid_argument("Soliton-Geschwindigkeit muss strikt kleiner als c = sqrt(K) sein.");
        }

        const T sgn = (polarity >= 0) ? static_cast<T>(1) : static_cast<T>(-1);
        const T beta = velocity / c;
        const T gamma = static_cast<T>(1) / std::sqrt(static_cast<T>(1) - beta * beta);
        const T inv_width = (mass_param * gamma) / c;

        T* x = field.data_x();
        T* v = field.data_v();
        const std::size_t n = field.size();

        for (std::size_t i = 0; i < n; ++i) {
            const T z = sgn * inv_width * (static_cast<T>(i) - center_index);
            x[i] = static_cast<T>(4) * std::atan(std::exp(z));
            v[i] = -sgn * static_cast<T>(2) * inv_width * velocity / std::cosh(z);
        }
    }

    /// Berechnet die lokale Energiedichte e_i >= 0 fuer jeden Knoten i im Sine-Gordon-Feld.
    static std::vector<T> sine_gordon_energy_density(const Field<T>& field,
                                                     const CouplingGraph<T>& graph,
                                                     T mass_param) {
        const std::size_t n = field.size();
        if (n != graph.size()) {
            throw std::invalid_argument("Dimension von Field und CouplingGraph stimmt nicht ueberein.");
        }
        const T* x = field.data_x();
        const T* v = field.data_v();
        const T m2 = mass_param * mass_param;
        std::vector<T> density(n, static_cast<T>(0));

        for (std::size_t i = 0; i < n; ++i) {
            const T e_kin = static_cast<T>(0.5) * v[i] * v[i];
            const T e_pot = m2 * (static_cast<T>(1) - std::cos(x[i]));
            T e_coup = static_cast<T>(0);
            for (const auto& link : graph.neighbors(i)) {
                const T diff = x[i] - x[link.target];
                e_coup += static_cast<T>(0.25) * link.weight * diff * diff;
            }
            density[i] = e_kin + e_pot + e_coup;
        }
        return density;
    }

    /// Berechnet die vollstaendige Sine-Gordon-Hamilton-Energie E = sum(e_i).
    static T sine_gordon_energy(const Field<T>& field,
                                const CouplingGraph<T>& graph,
                                T mass_param) {
        const auto density = sine_gordon_energy_density(field, graph, mass_param);
        T total = static_cast<T>(0);
        for (T e : density) {
            total += e;
        }
        return total;
    }

    /// Berechnet die topologische Ladung Q = (x_{N-1} - x_0) / (2 * pi).
    /// Fuer einen Kink gilt Q ~ +1, fuer einen Anti-Kink Q ~ -1, fuer Zustand 0 gilt Q = 0.
    static T topological_charge(const Field<T>& field) noexcept {
        if (field.size() < 2) return static_cast<T>(0);
        const T* x = field.data_x();
        return (x[field.size() - 1] - x[0]) / (static_cast<T>(2) * pi());
    }

    /// Berechnet den Energie-Schwerpunkt (Position des lokalisierten Teilchens) entlang 0..N-1.
    static T energy_center_of_mass(const std::vector<T>& density) noexcept {
        T weighted_sum = static_cast<T>(0);
        T total = static_cast<T>(0);
        for (std::size_t i = 0; i < density.size(); ++i) {
            weighted_sum += static_cast<T>(i) * density[i];
            total += density[i];
        }
        if (total <= static_cast<T>(0)) return static_cast<T>(0);
        return weighted_sum / total;
    }

    /// Inverse Participation Ratio (IPR) in [1/N, 1]:
    /// Misst, wie stark die Energie lokalisiert ist (hoher Wert = kompaktes Teilchen).
    static T localization_ipr(const std::vector<T>& density) noexcept {
        T sum = static_cast<T>(0);
        T sq_sum = static_cast<T>(0);
        for (T e : density) {
            sum += e;
            sq_sum += e * e;
        }
        if (sum <= static_cast<T>(0)) return static_cast<T>(0);
        return sq_sum / (sum * sum);
    }

    /// Berechnet die nichtlineare Beschleunigung a_i = -m^2 * sin(x_i) + sum K_ij * (x_j - x_i).
    static void compute_sine_gordon_accelerations(const Field<T>& field,
                                                  const CouplingGraph<T>& graph,
                                                  T mass_param,
                                                  std::vector<T>& acc_out) {
        const std::size_t n = field.size();
        if (n != graph.size()) {
            throw std::invalid_argument("Dimension von Field und CouplingGraph stimmt nicht ueberein.");
        }
        acc_out.resize(n);
        const T* x = field.data_x();
        const T m2 = mass_param * mass_param;

        for (std::size_t i = 0; i < n; ++i) {
            T a = -m2 * std::sin(x[i]);
            for (const auto& link : graph.neighbors(i)) {
                a += link.weight * (x[link.target] - x[i]);
            }
            acc_out[i] = a;
        }
    }

    /// Symplektischer Velocity-Verlet-Zeitschritt fuer das nichtlineare Sine-Gordon-Feld.
    static void step_sine_gordon(Field<T>& field,
                                 const CouplingGraph<T>& graph,
                                 T mass_param,
                                 T dt,
                                 std::vector<T>& scratch_acc) {
        const std::size_t n = field.size();
        T* x = field.data_x();
        T* v = field.data_v();
        const T half_dt = static_cast<T>(0.5) * dt;

        compute_sine_gordon_accelerations(field, graph, mass_param, scratch_acc);
        for (std::size_t i = 0; i < n; ++i) {
            v[i] += half_dt * scratch_acc[i];
            x[i] += dt * v[i];
        }

        compute_sine_gordon_accelerations(field, graph, mass_param, scratch_acc);
        for (std::size_t i = 0; i < n; ++i) {
            v[i] += half_dt * scratch_acc[i];
        }
    }

    /// Quantisierte Eigenfrequenz Omega_k der k-ten stehenden Welle auf einem Ring der Groesse N:
    /// Omega_k = sqrt(omega_0^2 + 4 * K * sin^2(pi * k / N)).
    static T ring_mode_frequency(std::size_t n, std::size_t mode_k, T omega_0, T coupling_k) {
        if (n == 0) {
            throw std::invalid_argument("Ringgroesse N muss > 0 sein.");
        }
        const T s = std::sin(pi() * static_cast<T>(mode_k) / static_cast<T>(n));
        return std::sqrt(omega_0 * omega_0 + static_cast<T>(4) * coupling_k * s * s);
    }

    /// Zerlegt ein Feld auf einem homogenen Ring (Groesse N) in die diskreten Eigenmoden k = 0..N-1
    /// und gibt die Energie jeder einzelnen quantisierten Mode zurueck (erfuellt Parseval: sum E_k == E_total).
    static std::vector<T> ring_mode_energies(const Field<T>& field, T omega_0, T coupling_k) {
        const std::size_t n = field.size();
        const T* x = field.data_x();
        const T* v = field.data_v();
        const T inv_n = static_cast<T>(1) / static_cast<T>(n);
        const T two_pi_over_n = static_cast<T>(2) * pi() * inv_n;

        std::vector<T> mode_e(n, static_cast<T>(0));
        for (std::size_t k = 0; k < n; ++k) {
            T xr = static_cast<T>(0), xi = static_cast<T>(0);
            T vr = static_cast<T>(0), vi = static_cast<T>(0);
            for (std::size_t j = 0; j < n; ++j) {
                const T angle = two_pi_over_n * static_cast<T>(k * j);
                const T ca = std::cos(angle);
                const T sa = std::sin(angle);
                xr += x[j] * ca;
                xi -= x[j] * sa;
                vr += v[j] * ca;
                vi -= v[j] * sa;
            }
            const T omega_k = ring_mode_frequency(n, k, omega_0, coupling_k);
            const T x_mag2 = (xr * xr + xi * xi) * inv_n;
            const T v_mag2 = (vr * vr + vi * vi) * inv_n;
            mode_e[k] = static_cast<T>(0.5) * (v_mag2 + omega_k * omega_k * x_mag2);
        }
        return mode_e;
    }
};

} // namespace uned
