#include "uned/nonlinear_solitons.hpp"
#include <cmath>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

char visualize_energy(double e) {
    if (e > 0.60) return '@';
    if (e > 0.30) return '#';
    if (e > 0.10) return '+';
    if (e > 0.02) return '.';
    return ' ';
}

int main() {
    using NL = uned::NonlinearFieldEngine<double>;

    const std::size_t N = 50;
    const double K = 4.0; // c = sqrt(4) = 2.0
    const double m = 0.6;
    auto chain = uned::CouplingGraph<double>::make_chain(N, K);

    uned::Field<double> field(N);
    NL::init_sine_gordon_kink(field, K, m, 10.0, 1.0, +1); // u = 0.5 * c
    std::vector<double> scratch;

    std::cout << "UNED // 05 Materie- & Soliton-Demo (Bewegtes Teilchen auf N=" << N << ", u=0.5*c)\n";
    std::cout << "Legende: [@/#/+/.] lokalisierte Energiedichte | [ ] Vakuum (Zustand 0)\n";
    std::cout << "--------------------------------------------------------------------------\n";

    const double dt = 0.01;
    for (int step = 0; step <= 3000; step += 1) {
        if (step % 500 == 0) {
            const auto dens = NL::sine_gordon_energy_density(field, chain, m);
            std::string bar(N, ' ');
            for (std::size_t i = 0; i < N; ++i) {
                bar[i] = visualize_energy(dens[i]);
            }
            const double e_tot = NL::sine_gordon_energy(field, chain, m);
            const double com = NL::energy_center_of_mass(dens);
            const double q = NL::topological_charge(field);
            std::cout << "t=" << std::setw(5) << std::fixed << std::setprecision(2) << (step * dt)
                      << " |" << bar << "|"
                      << " x=" << std::setw(5) << std::setprecision(1) << com
                      << " E=" << std::setprecision(3) << e_tot
                      << " Q=" << std::setprecision(2) << q << "\n";
        }
        NL::step_sine_gordon(field, chain, m, dt, scratch);
    }

    return 0;
}
