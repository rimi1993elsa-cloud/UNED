#include "uned/spacetime_metric.hpp"
#include <cmath>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

int main() {
    using Metric = uned::SpacetimeMetric<double>;
    using Engine = uned::ResonanceEngine<double>;

    const std::size_t N = 36;
    auto flat_chain = uned::CouplingGraph<double>::make_chain(N, 1.0);
    uned::Field<double> field(N, 0.2);
    std::vector<double> scratch;

    // Symmetrischer Startimpuls in der Mitte der Kette (Knoten 17 & 18)
    const std::size_t mid_l = N / 2 - 1;
    const std::size_t mid_r = N / 2;
    Engine::inject_balanced_displacement(field, mid_l, mid_r, 1.0);

    std::cout << "UNED // 04 Raumzeit- & Kausalitaetskegel-Demo (1D-Kette, N=" << N << ")\n";
    std::cout << "Legende: [*] innerhalb Kausalitaetskegel (|x| >= 0.02) | [.] kausal unberuehrt (Zustand 0)\n";
    std::cout << "--------------------------------------------------------------------------\n";

    const double dt = 0.02;
    for (int step = 0; step <= 600; ++step) {
        if (step % 75 == 0) {
            std::string row(N, '.');
            for (std::size_t i = 0; i < N; ++i) {
                if (std::abs(field.data_x()[i]) >= 0.02) {
                    row[i] = '*';
                }
            }
            std::cout << "t=" << std::setw(5) << std::fixed << std::setprecision(2) << (step * dt)
                      << " |" << row << "|"
                      << "  B=" << std::scientific << std::setprecision(1) << std::abs(field.net_balance()) << "\n";
        }
        Engine::step(field, flat_chain, dt, scratch);
    }

    // Vergleich: Flacher Raum (K=1.0) vs. verdichteter Korridor (K=4.0 auf Kanten 2..24)
    auto curved_chain = uned::CouplingGraph<double>::make_chain(N, 1.0);
    for (std::size_t e = 2; e < 24; ++e) {
        curved_chain.set_edge_weight(e, 4.0);
    }

    const double d_flat = Metric::geodesic_distances(flat_chain, 1)[24];
    const double d_curved = Metric::geodesic_distances(curved_chain, 1)[24];
    const auto arr_flat = Metric::measure_arrival_times(flat_chain, 0, 1, 1.0, 0.2, 0.02, 0.01, 4000);
    const auto arr_curved = Metric::measure_arrival_times(curved_chain, 0, 1, 1.0, 0.2, 0.02, 0.01, 4000);

    std::cout << "--------------------------------------------------------------------------\n";
    std::cout << "Emergente Geometrie-Aenderung (Knoten 1 -> Knoten 24):\n";
    std::cout << std::fixed << std::setprecision(3);
    std::cout << "  Flach   (K=1.0): Geodaete D = " << d_flat   << " | Gemessene Laufzeit t_arr = " << arr_flat[24] << "\n";
    std::cout << "  Gekruemmt (K=4.0): Geodaete D = " << d_curved << " | Gemessene Laufzeit t_arr = " << arr_curved[24] << "\n";
    return 0;
}
