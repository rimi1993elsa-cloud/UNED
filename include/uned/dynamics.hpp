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
 * @brief Symplektische Dynamik- und Resonanz-Engine (Velocity Verlet).
 *        Berechnet gekoppelte Wellenausbreitung in O(N + |E|) pro Zeitschritt
 *        unter strikter Energie- und Balance-Erhaltung sowie Zeitumkehrbarkeit.
 */
template <typename T = double>
class ResonanceEngine {
    static_assert(std::is_floating_point<T>::value,
                  "uned::ResonanceEngine erfordert einen Gleitkommatyp.");

public:
    /// Injiziert einen symmetrischen Positions-Impuls (+delta auf a, -delta auf b).
    /// Bewahrt die Gesamtbalance B(t) = 0 exakt.
    static void inject_balanced_displacement(Field<T>& field,
                                             std::size_t node_pos,
                                             std::size_t node_neg,
                                             T delta) {
        if (node_pos >= field.size() || node_neg >= field.size()) {
            throw std::out_of_range("Knotenindex ausserhalb des Feldes.");
        }
        field.data_x()[node_pos] += delta;
        field.data_x()[node_neg] -= delta;
    }

    /// Injiziert einen symmetrischen Geschwindigkeits-Impuls (+delta auf a, -delta auf b).
    /// Bewahrt den Gesamtimpuls P(t) = 0 exakt.
    static void inject_balanced_momentum(Field<T>& field,
                                         std::size_t node_pos,
                                         std::size_t node_neg,
                                         T delta) {
        if (node_pos >= field.size() || node_neg >= field.size()) {
            throw std::out_of_range("Knotenindex ausserhalb des Feldes.");
        }
        field.data_v()[node_pos] += delta;
        field.data_v()[node_neg] -= delta;
    }

    /// Berechnet die vollstaendige gekoppelte Hamilton-Energie:
    /// E = E_kin + E_lokal + 0.25 * sum_{i, j in N(i)} K_ij * (x_i - x_j)^2
    static T coupled_energy(const Field<T>& field, const CouplingGraph<T>& graph) {
        if (field.size() != graph.size()) {
            throw std::invalid_argument("Dimension von Field und CouplingGraph stimmt nicht ueberein.");
        }
        const std::size_t n = field.size();
        const T* x = field.data_x();
        T coupling_sum = static_cast<T>(0);

        for (std::size_t i = 0; i < n; ++i) {
            for (const auto& link : graph.neighbors(i)) {
                const T diff = x[i] - x[link.target];
                coupling_sum += link.weight * diff * diff;
            }
        }
        return field.total_energy() + static_cast<T>(0.25) * coupling_sum;
    }

    /// Berechnet die aktuelle Beschleunigung a_i = -omega_i^2 * x_i + sum K_ij * (x_j - x_i).
    static void compute_accelerations(const Field<T>& field,
                                      const CouplingGraph<T>& graph,
                                      std::vector<T>& acc_out) {
        const std::size_t n = field.size();
        if (n != graph.size()) {
            throw std::invalid_argument("Dimension von Field und CouplingGraph stimmt nicht ueberein.");
        }
        acc_out.resize(n);
        const T* x = field.data_x();
        const T* omega = field.data_omega();

        for (std::size_t i = 0; i < n; ++i) {
            T a = -(omega[i] * omega[i]) * x[i];
            for (const auto& link : graph.neighbors(i)) {
                a += link.weight * (x[link.target] - x[i]);
            }
            acc_out[i] = a;
        }
    }

    /// Fuehrt genau einen symplektischen Velocity-Verlet-Zeitschritt dt aus.
    static void step(Field<T>& field,
                     const CouplingGraph<T>& graph,
                     T dt,
                     std::vector<T>& scratch_acc) {
        const std::size_t n = field.size();
        T* x = field.data_x();
        T* v = field.data_v();
        const T half_dt = static_cast<T>(0.5) * dt;

        // 1. Beschleunigung a(t)
        compute_accelerations(field, graph, scratch_acc);

        // 2. Halbschritt Geschwindigkeit & Vollschritt Position
        for (std::size_t i = 0; i < n; ++i) {
            v[i] += half_dt * scratch_acc[i];
            x[i] += dt * v[i];
        }

        // 3. Neue Beschleunigung a(t + dt)
        compute_accelerations(field, graph, scratch_acc);

        // 4. Zweiter Halbschritt Geschwindigkeit
        for (std::size_t i = 0; i < n; ++i) {
            v[i] += half_dt * scratch_acc[i];
        }
    }

    /// Kehrt alle Impulse um (v -> -v) fuer Zeitumkehr-Verifikation.
    static void reverse_time(Field<T>& field) noexcept {
        T* v = field.data_v();
        for (std::size_t i = 0; i < field.size(); ++i) {
            v[i] = -v[i];
        }
    }
};

} // namespace uned
