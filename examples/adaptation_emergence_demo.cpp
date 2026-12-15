#include "uned/plasticity.hpp"
#include <cmath>
#include <iomanip>
#include <iostream>
#include <vector>

int main() {
    using Adaptive = uned::AdaptiveEngine<double>;
    using Resonance = uned::ResonanceEngine<double>;

    const std::size_t N = 8;
    uned::Field<double> field(N, 1.0);
    auto graph = uned::CouplingGraph<double>::make_ring(N, 1.0);
    std::vector<double> scratch;

    uned::PlasticityParams<double> params;
    params.learning_rate = 0.6;
    params.homeostasis_rate = 0.2;
    params.min_weight = 0.1;
    params.max_weight = 4.0;
    params.damping = 0.02;

    // Symmetrischer Startimpuls: Cluster A (0..3) = +1.0, Cluster B (4..7) = -1.0
    for (std::size_t i = 0; i < 4; ++i) {
        Resonance::inject_balanced_displacement(field, i, i + 4, 1.0);
    }

    std::cout << "UNED // 02 Adaptation & Emergenz-Demo (8-Knoten-Ring)\n";
    std::cout << "Cluster A (0-1-2-3) und Cluster B (4-5-6-7) schwingen gegenphasig.\n";
    std::cout << "Phase 1: Selbstorganisation | Phase 2: Rueckkehr zu Zustand 0 (Homoeostase)\n";
    std::cout << "--------------------------------------------------------------------------\n";

    const double dt = 0.01;
    for (int step = 0; step <= 1500; ++step) {
        if (step % 300 == 0) {
            const double w_inner = graph.edges()[0].weight;    // Kante (0, 1)
            const double w_bound = graph.edges()[3].weight;    // Kante (3, 4)
            const double var_k = Adaptive::coupling_variance(graph);
            const double bal = std::abs(field.net_balance());
            std::cout << "Phase 1 | t=" << std::setw(5) << std::fixed << std::setprecision(2) << (step * dt)
                      << " | K_inner(0-1)=" << std::setprecision(3) << w_inner
                      << " | K_grenze(3-4)=" << w_bound
                      << " | Var(K)=" << std::setprecision(4) << var_k
                      << " | B=" << std::scientific << std::setprecision(1) << bal << "\n";
        }
        Adaptive::step_adaptive(field, graph, params, dt, scratch);
    }

    // Phase 2: Rueckkehr zu Zustand 0 -> Homoeostase beobachten
    field.reset_to_zero();
    std::cout << "--------------------------------------------------------------------------\n";
    for (int step = 0; step <= 2000; ++step) {
        if (step % 500 == 0) {
            const double w_inner = graph.edges()[0].weight;
            const double w_bound = graph.edges()[3].weight;
            const double var_k = Adaptive::coupling_variance(graph);
            std::cout << "Phase 2 | t=" << std::setw(5) << std::fixed << std::setprecision(2) << (15.0 + step * dt)
                      << " | K_inner(0-1)=" << std::setprecision(3) << w_inner
                      << " | K_grenze(3-4)=" << w_bound
                      << " | Var(K)=" << std::setprecision(4) << var_k
                      << " | Zustand 0\n";
        }
        Adaptive::adapt_couplings(field, graph, params, dt);
    }

    return 0;
}
