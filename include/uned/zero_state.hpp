#pragma once

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <numeric>
#include <type_traits>
#include <vector>

namespace uned {

/**
 * @brief Hardware-agnostisches Zustandsfeld (Structure of Arrays) fuer beliebige Dimension N.
 *        Garantiert einen sauberen, deterministischen Zustand 0 bei Initialisierung und Reset.
 *
 * @tparam T Gleitkommatyp (z. B. float, double, long double). Standard: double.
 */
template <typename T = double>
class Field {
    static_assert(std::is_floating_point<T>::value,
                  "uned::Field erfordert einen Gleitkommatyp (float, double, long double).");

public:
    explicit Field(std::size_t dimension, T default_omega = static_cast<T>(1.0))
        : n_(dimension),
          x_(dimension, static_cast<T>(0)),
          v_(dimension, static_cast<T>(0)),
          omega_(dimension, default_omega) {}

    /// Setzt das gesamte Feld verlustfrei und deterministisch in den Zustand 0 zurueck.
    void reset_to_zero() noexcept {
        std::fill(x_.begin(), x_.end(), static_cast<T>(0));
        std::fill(v_.begin(), v_.end(), static_cast<T>(0));
    }

    /// Berechnet die Netto-Balance B(t) = sum(x_i). Im Zustand 0 exakt 0.
    T net_balance() const noexcept {
        return std::accumulate(x_.begin(), x_.end(), static_cast<T>(0));
    }

    /// Berechnet die Summe der Impulse P(t) = sum(v_i).
    T net_momentum() const noexcept {
        return std::accumulate(v_.begin(), v_.end(), static_cast<T>(0));
    }

    /// Berechnet die lokale (ungekoppelte) Energie E_0(x, v) = 0.5 * sum(v_i^2 + (omega_i * x_i)^2).
    T total_energy() const noexcept {
        T sum = static_cast<T>(0);
        for (std::size_t i = 0; i < n_; ++i) {
            const T wx = omega_[i] * x_[i];
            sum += (v_[i] * v_[i]) + (wx * wx);
        }
        return static_cast<T>(0.5) * sum;
    }

    /// Prueft alle mathematischen Invarianten des Zustands 0 gegen eine Toleranz epsilon.
    bool verify_zero_invariants(T epsilon = static_cast<T>(1e-12)) const noexcept {
        return (std::abs(net_balance()) <= epsilon) &&
               (std::abs(total_energy()) <= epsilon);
    }

    // Standard-Speicherzugriff fuer beliebige Rechen-, Simulations- oder ML-Schnittstellen
    std::size_t size() const noexcept { return n_; }
    T* data_x() noexcept { return x_.data(); }
    T* data_v() noexcept { return v_.data(); }
    T* data_omega() noexcept { return omega_.data(); }

    const T* data_x() const noexcept { return x_.data(); }
    const T* data_v() const noexcept { return v_.data(); }
    const T* data_omega() const noexcept { return omega_.data(); }

private:
    std::size_t n_;
    std::vector<T> x_;      // Auslenkung / Zustand
    std::vector<T> v_;      // Impuls / Aenderungsrate
    std::vector<T> omega_;  // Variable Eigenfrequenz pro Knoten
};

} // namespace uned
