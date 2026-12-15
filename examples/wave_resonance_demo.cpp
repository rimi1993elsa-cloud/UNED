#include "uned/dynamics.hpp"
#include <cmath>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

// Wandelt eine Auslenkung x in ein lesbares ASCII-Zeichen um
char visualize_amplitude(double x) {
    if (x >  0.50) return '#';
    if (x >  0.20) return '+';
    if (x >  0.04) return '.';
    if (x < -0.50) return 'W';
    if (x < -0.20) return '-';
    if (x < -0.04) return ',';
    return ' ';
}

int main() {
    using Engine = uned::ResonanceEngine<double>;

    const std::size_t N = 40;
    uned::Field<double> field(N, 0.25);
    auto ring = uned::CouplingGraph<double>::make_ring(N, 4.0);
    std::vector<double> scratch;

    // Symmetrischer Impuls in der Mitte des Feldes
    Engine::inject_balanced_displacement(field, N / 2 - 1, N / 2, 1.0);
    const double e0 = Engine::coupled_energy(field, ring);

    std::cout << "UNED // 01 Wellen- & Resonanz-Demo (N=" << N << ", Ring-Topologie)\n";
    std::cout << "Legende: [#/+/.] positiv | [ ] Zustand 0 | [W/-/,] negativ\n";
    std::cout << "--------------------------------------------------------------------------\n";

    const double dt = 0.02;
    for (int step = 0; step <= 200; ++step) {
        if (step % 20 == 0) {
            std::string bar(N, ' ');
            for (std::size_t i = 0; i < N; ++i) {
                bar[i] = visualize_amplitude(field.data_x()[i]);
            }
            const double e = Engine::coupled_energy(field, ring);
            const double b = field.net_balance();
            std::cout << "t=" << std::setw(4) << std::fixed << std::setprecision(2) << (step * dt)
                      << " |" << bar << "|"
                      << "  E=" << std::setprecision(6) << e
                      << "  dE=" << std::scientific << std::setprecision(2) << std::abs(e - e0)
                      << "  B=" << std::abs(b) << "\n";
        }
        Engine::step(field, ring, dt, scratch);
    }

    return 0;
}
