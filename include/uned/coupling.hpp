#pragma once

#include <cstddef>
#include <stdexcept>
#include <type_traits>
#include <vector>

namespace uned {

/**
 * @brief Flexible, symmetrische Kopplungstopologie (Adjazenzliste) fuer beliebige Dimension N.
 *        Unterstuetzt beliebige Graphen (Kette, Ring, Gitter, benutzerdefinierte Netzwerke)
 *        ohne starre Vorgaben an Groesse oder Struktur.
 */
template <typename T = double>
class CouplingGraph {
    static_assert(std::is_floating_point<T>::value,
                  "uned::CouplingGraph erfordert einen Gleitkommatyp.");

public:
    struct Link {
        std::size_t target;
        T weight;
    };

    explicit CouplingGraph(std::size_t dimension) : adj_(dimension) {}

    /// Fuegt eine symmetrische Verbindung K_ij = K_ji >= 0 zwischen Knoten a und b hinzu.
    void add_symmetric_link(std::size_t a, std::size_t b, T weight) {
        if (a >= adj_.size() || b >= adj_.size()) {
            throw std::out_of_range("Knotenindex ausserhalb der Dimension N.");
        }
        if (a == b) {
            return; // Selbstkopplung traegt nicht zu (x_j - x_i) bei
        }
        if (weight < static_cast<T>(0)) {
            throw std::invalid_argument("Kopplungsgewicht muss >= 0 sein.");
        }
        adj_[a].push_back({b, weight});
        adj_[b].push_back({a, weight});
    }

    /// Erzeugt eine 1D-Kette mit variabler Laenge N und Kopplungsstaerke k.
    static CouplingGraph<T> make_chain(std::size_t n, T k) {
        CouplingGraph<T> g(n);
        for (std::size_t i = 0; i + 1 < n; ++i) {
            g.add_symmetric_link(i, i + 1, k);
        }
        return g;
    }

    /// Erzeugt einen geschlossenen Ring mit variabler Laenge N und Kopplungsstaerke k.
    static CouplingGraph<T> make_ring(std::size_t n, T k) {
        CouplingGraph<T> g = make_chain(n, k);
        if (n > 2) {
            g.add_symmetric_link(n - 1, 0, k);
        }
        return g;
    }

    std::size_t size() const noexcept { return adj_.size(); }
    const std::vector<Link>& neighbors(std::size_t i) const noexcept { return adj_[i]; }

private:
    std::vector<std::vector<Link>> adj_;
};

} // namespace uned
