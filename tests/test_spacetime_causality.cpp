#include "uned/spacetime_metric.hpp"
#include <cassert>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <vector>

int main() {
    using Metric = uned::SpacetimeMetric<double>;

    // =========================================================================
    // Test 1: Metrik-Axiome auf verschiedenen Graphen (Kette, Ring, gewichtet)
    // =========================================================================
    {
        auto chain = uned::CouplingGraph<double>::make_chain(12, 4.0);
        auto d_chain = Metric::all_pairs_distances(chain);
        assert(Metric::verify_metric_axioms(d_chain, 1e-12));
        // Bei K = 4.0 ist d_eff = 1/sqrt(4) = 0.5 pro Kante -> D(0, 10) == 5.0
        assert(std::abs(d_chain[0][10] - 5.0) <= 1e-12);

        auto ring = uned::CouplingGraph<double>::make_ring(10, 1.0);
        auto d_ring = Metric::all_pairs_distances(ring);
        assert(Metric::verify_metric_axioms(d_ring, 1e-12));
        // Kuerzester Weg auf 10er-Ring von 0 nach 8 geht rueckwaerts ueber 9 -> Distanz 2.0
        assert(std::abs(d_ring[0][8] - 2.0) <= 1e-12);

        // Unregelmaessig gewichteter Graph
        uned::CouplingGraph<double> custom(6);
        custom.add_symmetric_link(0, 1, 1.0);
        custom.add_symmetric_link(1, 2, 1.0);
        custom.add_symmetric_link(0, 2, 0.25); // Schwaecherer direkter Pfad (d=2.0) vs Umweg (d=2.0)
        custom.add_symmetric_link(2, 3, 9.0);  // Starke Verbindung -> kurze Distanz (1/3)
        custom.add_symmetric_link(3, 4, 4.0);
        custom.add_symmetric_link(4, 5, 16.0);
        auto d_custom = Metric::all_pairs_distances(custom);
        assert(Metric::verify_metric_axioms(d_custom, 1e-12));
    }

    // =========================================================================
    // Test 2: Kausalitaetskegel & endliche Signalgeschwindigkeit auf 1D-Kette
    // =========================================================================
    const std::size_t N = 32;
    auto flat_chain = uned::CouplingGraph<double>::make_chain(N, 1.0);

    // Symmetrischer Impuls am linken Rand (Knoten 0 positiv, Knoten 1 negativ)
    const double dt = 0.01;
    const double threshold = 0.02;
    const auto arrivals_flat = Metric::measure_arrival_times(
        flat_chain, 0, 1, 1.0, 0.2, threshold, dt, 3000
    );

    // Entfernte Knoten sind bei t=0 kausal unberuehrt (t_arr > 0)
    assert(arrivals_flat[1] == 0.0);
    assert(arrivals_flat[10] > 0.5);
    assert(arrivals_flat[20] > arrivals_flat[10]);

    // Strenge Monotonie der Ankunftszeit mit wachsender emergenter Distanz
    for (std::size_t i = 2; i + 1 < N - 2; ++i) {
        assert(std::isfinite(arrivals_flat[i]));
        assert(arrivals_flat[i + 1] > arrivals_flat[i]);
    }

    // Kausalitaetskegel-Check: Bei Radius 5.0 ab Knoten 0 duerfen nur Knoten 0..5 enthalten sein
    const auto cone = Metric::causal_cone(flat_chain, 0, 5.0 + 1e-9);
    assert(cone.size() == 6);

    // =========================================================================
    // Test 3: Dynamische Geometrie / Emergente Raumkruemmung
    // Verstaerkt man die Kopplung K_ij im Korridor (Knoten 2..20) von 1.0 auf 4.0,
    // muessen sich sowohl die theoretische Geodaete D(1, 20) als auch die reale
    // Wellenlaufzeit t_arr(1 -> 20) deutlich verkuerzen.
    // =========================================================================
    auto curved_chain = uned::CouplingGraph<double>::make_chain(N, 1.0);
    for (std::size_t e = 2; e < 20; ++e) {
        curved_chain.set_edge_weight(e, 4.0);
    }

    const double dist_flat = Metric::geodesic_distances(flat_chain, 1)[20];
    const double dist_curved = Metric::geodesic_distances(curved_chain, 1)[20];
    assert(dist_curved < dist_flat * 0.6);

    const auto arrivals_curved = Metric::measure_arrival_times(
        curved_chain, 0, 1, 1.0, 0.2, threshold, dt, 3000
    );
    const double t_flat = arrivals_flat[20];
    const double t_curved = arrivals_curved[20];
    assert(std::isfinite(t_flat) && std::isfinite(t_curved));
    assert(t_curved < t_flat * 0.65);

    std::cout << "[PASS] UNED 04_SPACETIME_CAUSALITY: Metrik-Axiome, Kausalitaetskegel & "
              << "dynamische Kruemmung (D: " << dist_flat << " -> " << dist_curved
              << ", t_arr: " << t_flat << " -> " << t_curved << ") verifiziert.\n";
    return 0;
}
