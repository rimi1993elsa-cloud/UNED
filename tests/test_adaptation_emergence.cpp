#include "uned/plasticity.hpp"
#include <cassert>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <vector>

// Hilfsfunktion: Prueft, ob K_ij == K_ji fuer jede Kante exakt erfuellt ist
static bool verify_graph_symmetry(const uned::CouplingGraph<double>& graph) {
    for (const auto& e : graph.edges()) {
        const double w_ab = graph.neighbors(e.a)[e.adj_idx_a].weight;
        const double w_ba = graph.neighbors(e.b)[e.adj_idx_b].weight;
        if (w_ab != w_ba || w_ab != e.weight) {
            return false;
        }
    }
    return true;
}

int main() {
    using Adaptive = uned::AdaptiveEngine<double>;
    using Resonance = uned::ResonanceEngine<double>;

    // 1. Setup: 8 Knoten als Ring mit homogenem Basisgewicht 1.0
    const std::size_t N = 8;
    uned::Field<double> field(N, 1.0);
    auto graph = uned::CouplingGraph<double>::make_ring(N, 1.0);
    std::vector<double> scratch;

    uned::PlasticityParams<double> params;
    params.learning_rate = 0.5;
    params.homeostasis_rate = 0.25;
    params.min_weight = 0.1;
    params.max_weight = 4.0;
    params.damping = 0.05;

    // Ausgangszustand: Homogen (Varianz = 0), Zustand 0
    assert(field.verify_zero_invariants(1e-12));
    assert(std::abs(Adaptive::coupling_variance(graph)) <= 1e-12);
    assert(verify_graph_symmetry(graph));

    // 2. Symmetrisches Cluster-Muster injizieren:
    //    Gruppe A (Knoten 0,1,2,3) positiv (+1.0), Gruppe B (Knoten 4,5,6,7) negativ (-1.0)
    //    -> Gesamtbalance B(0) = 0 exakt!
    for (std::size_t i = 0; i < 4; ++i) {
        Resonance::inject_balanced_displacement(field, i, i + 4, 1.0);
    }
    assert(std::abs(field.net_balance()) <= 1e-12);

    // 3. Adaptive Simulation ueber 2.000 Schritte (mit periodischer Muster-Auffrischung)
    const double dt = 0.01;
    for (int step = 0; step < 2000; ++step) {
        Adaptive::step_adaptive(field, graph, params, dt, scratch);

        // Invariante A: Netto-Balance bleibt trotz Plastizitaet & Daempfung exakt 0
        assert(std::abs(field.net_balance()) <= 1e-10);

        // Invariante B: Alle Gewichte bleiben innerhalb [min_weight, max_weight]
        for (const auto& e : graph.edges()) {
            assert(e.weight >= params.min_weight - 1e-12);
            assert(e.weight <= params.max_weight + 1e-12);
        }
    }

    // Invariante C: Symmetrie K_ij == K_ji exakt gewahrt
    assert(verify_graph_symmetry(graph));

    // Invariante D: Echte Emergenz / Strukturdifferenzierung
    // Verbindungen innerhalb gleichphasiger Gruppen (z. B. 0-1, 1-2, 4-5) muessen staerker sein
    // als Grenzverbindungen zwischen gegenphasigen Gruppen (3-4, 7-0).
    const double inner_weight = graph.edges()[0].weight;    // Kante (0, 1) - gleichphasig
    const double boundary_weight = graph.edges()[3].weight; // Kante (3, 4) - gegenphasig
    const double variance = Adaptive::coupling_variance(graph);

    assert(inner_weight > 1.0);
    assert(boundary_weight < 1.0);
    assert(inner_weight > boundary_weight);
    assert(variance > 0.01);

    // 4. Homoeostase-Test: Feld auf Zustand 0 setzen -> Gewichte kehren zu K_base (1.0) zurueck
    field.reset_to_zero();
    for (int step = 0; step < 4000; ++step) {
        Adaptive::adapt_couplings(field, graph, params, dt);
    }
    for (const auto& e : graph.edges()) {
        assert(std::abs(e.weight - e.base_weight) < 0.05);
    }
    assert(verify_graph_symmetry(graph));

    std::cout << "[PASS] UNED 02_ADAPTATION_EMERGENCE: "
              << "Symmetrie, Balance, Differenzierung (inner=" << inner_weight
              << " > boundary=" << boundary_weight
              << ", Var=" << variance << ") & Homoeostase verifiziert.\n";
    return 0;
}
