#pragma once

#include "uned/coupling.hpp"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstddef>
#include <cstring>
#include <stdexcept>
#include <type_traits>
#include <vector>

namespace uned {

/**
 * @brief Dezentrales Netzwerk- & Konsens-Zustandsmodell (Stufe 03).
 *        Jeder Knoten besitzt eine Phase theta_i, eine Eigenfrequenz omega_i und
 *        einen flexiblen lokalen Kapazitaetsbeitrag capacity_i in [0, 1].
 */
template <typename T = double>
class DecentralizedMesh {
    static_assert(std::is_floating_point<T>::value,
                  "uned::DecentralizedMesh erfordert einen Gleitkommatyp.");

public:
    explicit DecentralizedMesh(std::size_t node_count,
                             T default_omega = static_cast<T>(0.0),
                             T default_capacity = static_cast<T>(0.1))
        : n_(node_count),
          phases_(node_count, static_cast<T>(0)),
          omegas_(node_count, default_omega),
          capacities_(node_count, static_cast<T>(0)) {
        for (std::size_t i = 0; i < n_; ++i) {
            set_capacity(i, default_capacity);
        }
    }

    /// Setzt alle Phasen auf 0 und alle Kapazitaeten auf 0 (Zustand 0 der Netzwerkebene).
    void reset_to_zero() noexcept {
        std::fill(phases_.begin(), phases_.end(), static_cast<T>(0));
        std::fill(capacities_.begin(), capacities_.end(), static_cast<T>(0));
    }

    /// Setzt den flexiblen Kapazitaetsbeitrag eines Knotens (begrenzt auf [0, 1]).
    void set_capacity(std::size_t node, T c) {
        if (node >= n_) {
            throw std::out_of_range("Knotenindex ausserhalb des Netzwerks.");
        }
        if (c < static_cast<T>(0) || c > static_cast<T>(1)) {
            throw std::invalid_argument("Kapazitaetsbeitrag muss im Bereich [0, 1] liegen.");
        }
        capacities_[node] = c;
    }

    /// Summe aller flexiblen Kapazitaetsbeitraege im Netzwerk.
    T total_capacity() const noexcept {
        T sum = static_cast<T>(0);
        for (T c : capacities_) {
            sum += c;
        }
        return sum;
    }

    /// Berechnet den Kuramoto-Ordnungsparameter R in [0, 1] als Mass fuer kollektive Kohaerenz.
    T order_parameter() const noexcept {
        if (n_ == 0) return static_cast<T>(0);
        T sum_cos = static_cast<T>(0);
        T sum_sin = static_cast<T>(0);
        for (std::size_t i = 0; i < n_; ++i) {
            sum_cos += std::cos(phases_[i]);
            sum_sin += std::sin(phases_[i]);
        }
        const T inv_n = static_cast<T>(1) / static_cast<T>(n_);
        const T mean_cos = sum_cos * inv_n;
        const T mean_sin = sum_sin * inv_n;
        return std::sqrt(mean_cos * mean_cos + mean_sin * mean_sin);
    }

    /// Fuehrt einen dezentralen Synchronisationsschritt (RK2 / Heun) rein lokal aus.
    /// Jeder Knoten nutzt ausschliesslich seine direkten Nachbarn und seine eigene Kapazitaet.
    void step_synchronization(const CouplingGraph<T>& graph, T dt) {
        if (graph.size() != n_) {
            throw std::invalid_argument("Netzwerkdimension stimmt nicht mit Kopplungsgraph ueberein.");
        }
        scratch_k1_.resize(n_);
        scratch_pred_.resize(n_);
        scratch_k2_.resize(n_);

        compute_derivatives(phases_, graph, scratch_k1_);
        for (std::size_t i = 0; i < n_; ++i) {
            scratch_pred_[i] = phases_[i] + dt * scratch_k1_[i];
        }

        compute_derivatives(scratch_pred_, graph, scratch_k2_);
        const T half_dt = static_cast<T>(0.5) * dt;
        for (std::size_t i = 0; i < n_; ++i) {
            phases_[i] += half_dt * (scratch_k1_[i] + scratch_k2_[i]);
        }
    }

    /// Berechnet einen deterministischen 64-Bit-Zustands-Fingerprint (FNV-1a) ueber die Phasen.
    /// Ermoeglicht dezentrale Integritaets- und Konsistenzpruefung ohne externe Bibliotheken.
    std::uint64_t state_digest() const noexcept {
        constexpr std::uint64_t fnv_offset = 14695981039346656037ULL;
        constexpr std::uint64_t fnv_prime  = 1099511628211ULL;

        std::uint64_t hash = fnv_offset;
        for (T val : phases_) {
            std::uint64_t bits = 0;
            const double d = static_cast<double>(val);
            std::memcpy(&bits, &d, sizeof(bits));
            for (int byte_idx = 0; byte_idx < 8; ++byte_idx) {
                const std::uint8_t b = static_cast<std::uint8_t>((bits >> (byte_idx * 8)) & 0xFFU);
                hash ^= static_cast<std::uint64_t>(b);
                hash *= fnv_prime;
            }
        }
        return hash;
    }

    std::size_t size() const noexcept { return n_; }
    T* data_phases() noexcept { return phases_.data(); }
    T* data_omegas() noexcept { return omegas_.data(); }
    T* data_capacities() noexcept { return capacities_.data(); }

    const T* data_phases() const noexcept { return phases_.data(); }
    const T* data_omegas() const noexcept { return omegas_.data(); }
    const T* data_capacities() const noexcept { return capacities_.data(); }

private:
    void compute_derivatives(const std::vector<T>& theta,
                             const CouplingGraph<T>& graph,
                             std::vector<T>& dtheta_out) const noexcept {
        for (std::size_t i = 0; i < n_; ++i) {
            T coupling_term = static_cast<T>(0);
            for (const auto& link : graph.neighbors(i)) {
                coupling_term += link.weight * std::sin(theta[link.target] - theta[i]);
            }
            dtheta_out[i] = omegas_[i] + capacities_[i] * coupling_term;
        }
    }

    std::size_t n_;
    std::vector<T> phases_;
    std::vector<T> omegas_;
    std::vector<T> capacities_;

    mutable std::vector<T> scratch_k1_;
    mutable std::vector<T> scratch_pred_;
    mutable std::vector<T> scratch_k2_;
};

} // namespace uned
