#pragma once

#include <cstddef>
#include <stdexcept>
#include <type_traits>
#include <vector>

namespace uned {

/**
 * @brief Flexible, symmetrische Kopplungstopologie fuer beliebige Dimension N.
 *        Garantiert strukturelle Symmetrie K_ij = K_ji sowohl fuer statische (Stufe 01)
 *        als auch fuer adaptive, plastische Verbindungen (Stufe 02).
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

    struct UndirectedEdge {
        std::size_t a;
        std::size_t b;
        T weight;
        T base_weight;
        std::size_t adj_idx_a; // Index in adj_[a]
        std::size_t adj_idx_b; // Index in adj_[b]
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
        const std::size_t idx_a = adj_[a].size();
        const std::size_t idx_b = adj_[b].size();
        adj_[a].push_back({b, weight});
        adj_[b].push_back({a, weight});
        edges_.push_back({a, b, weight, weight, idx_a, idx_b});
    }

    /// Aktualisiert das Gewicht einer ungerichteten Kante atomar und symmetrisch (K_ij = K_ji).
    void set_edge_weight(std::size_t edge_index, T new_weight) {
        if (edge_index >= edges_.size()) {
            throw std::out_of_range("Kantenindex ausserhalb des Graphen.");
        }
        if (new_weight < static_cast<T>(0)) {
            throw std::invalid_argument("Kopplungsgewicht muss >= 0 sein.");
        }
        UndirectedEdge& e = edges_[edge_index];
        e.weight = new_weight;
        adj_[e.a][e.adj_idx_a].weight = new_weight;
        adj_[e.b][e.adj_idx_b].weight = new_weight;
    }

    /// Setzt alle Kanten auf ihre urspruenglichen Basisgewichte zurueck.
    void reset_weights_to_base() noexcept {
        for (std::size_t i = 0; i < edges_.size(); ++i) {
            UndirectedEdge& e = edges_[i];
            e.weight = e.base_weight;
            adj_[e.a][e.adj_idx_a].weight = e.base_weight;
            adj_[e.b][e.adj_idx_b].weight = e.base_weight;
        }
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
    std::size_t edge_count() const noexcept { return edges_.size(); }
    const std::vector<Link>& neighbors(std::size_t i) const noexcept { return adj_[i]; }
    const std::vector<UndirectedEdge>& edges() const noexcept { return edges_; }

private:
    std::vector<std::vector<Link>> adj_;
    std::vector<UndirectedEdge> edges_;
};

} // namespace uned
