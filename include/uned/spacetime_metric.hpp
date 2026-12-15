#pragma once

#include "uned/coupling.hpp"
#include "uned/dynamics.hpp"
#include "uned/zero_state.hpp"
#include <cmath>
#include <cstddef>
#include <functional>
#include <limits>
#include <queue>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

namespace uned {

/**
 * @brief Emergente Raumzeit-Metrik, Geodaeten und Kausalitaetskegel (Stufe 04).
 *        Leitet Abstand, Kausalitaetshorizonte und dynamische Geometrie ausschliesslich
 *        aus der lokalen Kopplungsstruktur K_ij ab - ohne vorgegebenen Hintergrundraum.
 */
template <typename T = double>
class SpacetimeMetric {
    static_assert(std::is_floating_point<T>::value,
                  "uned::SpacetimeMetric erfordert einen Gleitkommatyp.");

public:
    static constexpr T infinity() noexcept {
        return std::numeric_limits<T>::infinity();
    }

    /// Lokale effektive Distanz einer Verbindung: d_eff = 1 / sqrt(K_ij).
    /// Fuer K_ij <= 0 gilt d_eff = infinity (keine direkte kausale Verbindung).
    static T edge_distance(T weight) noexcept {
        if (weight <= static_cast<T>(0)) {
            return infinity();
        }
        return static_cast<T>(1) / std::sqrt(weight);
    }

    /// Berechnet die emergenten geodaetischen Distanzen D(source, j) zu allen Knoten j
    /// mittels Dijkstra-Algorithmus in O((N + |E|) log N).
    static std::vector<T> geodesic_distances(const CouplingGraph<T>& graph, std::size_t source) {
        const std::size_t n = graph.size();
        if (source >= n) {
            throw std::out_of_range("Quellknoten ausserhalb der Graph-Dimension N.");
        }

        std::vector<T> dist(n, infinity());
        dist[source] = static_cast<T>(0);

        using Entry = std::pair<T, std::size_t>;
        std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> pq;
        pq.push({static_cast<T>(0), source});

        while (!pq.empty()) {
            const auto [d_u, u] = pq.top();
            pq.pop();

            if (d_u > dist[u]) {
                continue;
            }

            for (const auto& link : graph.neighbors(u)) {
                const T step_d = edge_distance(link.weight);
                if (!std::isfinite(step_d)) {
                    continue;
                }
                const T cand = d_u + step_d;
                if (cand < dist[link.target]) {
                    dist[link.target] = cand;
                    pq.push({cand, link.target});
                }
            }
        }
        return dist;
    }

    /// Berechnet die volle symmetrische Distanzmatrix D(i, j) fuer alle Knotenpaare.
    static std::vector<std::vector<T>> all_pairs_distances(const CouplingGraph<T>& graph) {
        const std::size_t n = graph.size();
        std::vector<std::vector<T>> matrix(n);
        for (std::size_t i = 0; i < n; ++i) {
            matrix[i] = geodesic_distances(graph, i);
        }
        return matrix;
    }

    /// Prueft die mathematischen Metrik-Axiome (Identitaet, Symmetrie, Dreiecksungleichung)
    /// auf der berechneten Distanzmatrix gegen eine Toleranz epsilon.
    static bool verify_metric_axioms(const std::vector<std::vector<T>>& dist,
                                     T epsilon = static_cast<T>(1e-12)) noexcept {
        const std::size_t n = dist.size();
        for (std::size_t i = 0; i < n; ++i) {
            if (dist[i].size() != n) return false;
            // 1. Identitaet: D(i, i) == 0
            if (std::abs(dist[i][i]) > epsilon) return false;

            for (std::size_t j = 0; j < n; ++j) {
                const T d_ij = dist[i][j];
                const T d_ji = dist[j][i];
                // 2. Nicht-Negativitaet & Symmetrie
                if (d_ij < -epsilon) return false;
                if (std::isfinite(d_ij) != std::isfinite(d_ji)) return false;
                if (std::isfinite(d_ij) && std::abs(d_ij - d_ji) > epsilon) return false;

                // 3. Dreiecksungleichung: D(i, k) <= D(i, j) + D(j, k)
                for (std::size_t k = 0; k < n; ++k) {
                    if (std::isfinite(d_ij) && std::isfinite(dist[j][k])) {
                        if (dist[i][k] > d_ij + dist[j][k] + epsilon) {
                            return false;
                        }
                    }
                }
            }
        }
        return true;
    }

    /// Bestimmt alle Knoten, die innerhalb eines Kausalitaetskegels mit Radius max_distance liegen.
    static std::vector<std::size_t> causal_cone(const CouplingGraph<T>& graph,
                                                std::size_t source,
                                                T max_distance) {
        const auto dist = geodesic_distances(graph, source);
        std::vector<std::size_t> reachable;
        for (std::size_t i = 0; i < dist.size(); ++i) {
            if (dist[i] <= max_distance) {
                reachable.push_back(i);
            }
        }
        return reachable;
    }

    /// Misst empirisch die Signal-Ankunftszeiten t_arr(source -> j) ueber die reale
    /// Velocity-Verlet-Dynamik aus Stufe 01.
    /// Startet mit einem symmetrischen Impuls bei (source_pos, source_neg) aus Zustand 0.
    /// Gibt fuer jeden Knoten den ersten Zeitpunkt t zurueck, an dem |x_j(t)| >= threshold
    /// (oder infinity, falls die Welle den Knoten bis max_steps nicht erreicht).
    static std::vector<T> measure_arrival_times(const CouplingGraph<T>& graph,
                                                std::size_t source_pos,
                                                std::size_t source_neg,
                                                T impulse_delta,
                                                T default_omega,
                                                T threshold,
                                                T dt,
                                                std::size_t max_steps) {
        const std::size_t n = graph.size();
        Field<T> field(n, default_omega);
        std::vector<T> scratch;

        ResonanceEngine<T>::inject_balanced_displacement(field, source_pos, source_neg, impulse_delta);

        std::vector<T> arrival(n, infinity());
        for (std::size_t i = 0; i < n; ++i) {
            if (std::abs(field.data_x()[i]) >= threshold) {
                arrival[i] = static_cast<T>(0);
            }
        }

        for (std::size_t step = 1; step <= max_steps; ++step) {
            ResonanceEngine<T>::step(field, graph, dt, scratch);
            const T t_now = static_cast<T>(step) * dt;
            const T* x = field.data_x();
            for (std::size_t i = 0; i < n; ++i) {
                if (!std::isfinite(arrival[i]) && std::abs(x[i]) >= threshold) {
                    arrival[i] = t_now;
                }
            }
        }
        return arrival;
    }
};

} // namespace uned
