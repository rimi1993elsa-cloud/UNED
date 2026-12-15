#include "uned/dynamics.hpp"
#include <cassert>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <vector>

int main() {
    using Engine = uned::ResonanceEngine<double>;

    // 1. Setup: Variable Dimension N=32 als Ring-Topologie
    const std::size_t N = 32;
    uned::Field<double> field(N, 0.5); // gemeinsame Grundfrequenz omega = 0.5
    auto ring = uned::CouplingGraph<double>::make_ring(N, 2.0);
    std::vector<double> scratch;

    // Start im Zustand 0
    assert(field.verify_zero_invariants(1e-12));
    assert(std::abs(Engine::coupled_energy(field, ring)) <= 1e-12);

    // 2. Symmetrischer Impuls (+1.0 auf Knoten 0, -1.0 auf Knoten 1)
    Engine::inject_balanced_displacement(field, 0, 1, 1.0);
    Engine::inject_balanced_momentum(field, 0, 1, 0.25);

    const double initial_energy = Engine::coupled_energy(field, ring);
    assert(initial_energy > 0.0);
    assert(std::abs(field.net_balance()) <= 1e-12);
    assert(std::abs(field.net_momentum()) <= 1e-12);

    // Kopie des Startzustands fuer Zeitumkehr-Test
    std::vector<double> start_x(field.data_x(), field.data_x() + N);
    std::vector<double> start_v(field.data_v(), field.data_v() + N);

    // 3. Langzeit-Simulation: 5.000 Schritte (dt = 0.01)
    const double dt = 0.005;
    const int steps = 10000;
    double max_rel_energy_err = 0.0;
    bool wave_reached_opposite_side = false;

    for (int s = 0; s < steps; ++s) {
        Engine::step(field, ring, dt, scratch);

        // Balance-Erhaltung pruefen
        assert(std::abs(field.net_balance()) <= 1e-10);

        // Energieerhaltung pruefen
        const double e = Engine::coupled_energy(field, ring);
        const double rel_err = std::abs(e - initial_energy) / initial_energy;
        if (rel_err > max_rel_energy_err) {
            max_rel_energy_err = rel_err;
        }
        assert(rel_err < 1e-4);

        // Pruefen, ob die Welle die gegenueberliegende Seite (Knoten N/2) erreicht
        if (std::abs(field.data_x()[N / 2]) > 0.05) {
            wave_reached_opposite_side = true;
        }
    }
    assert(wave_reached_opposite_side);

    // 4. Zeitumkehrbarkeit pruefen: Impulse umkehren und 5.000 Schritte zuruecklaufen
    Engine::reverse_time(field);
    for (int s = 0; s < steps; ++s) {
        Engine::step(field, ring, dt, scratch);
    }
    Engine::reverse_time(field);

    double max_reversibility_err = 0.0;
    for (std::size_t i = 0; i < N; ++i) {
        const double ex = std::abs(field.data_x()[i] - start_x[i]);
        const double ev = std::abs(field.data_v()[i] - start_v[i]);
        if (ex > max_reversibility_err) max_reversibility_err = ex;
        if (ev > max_reversibility_err) max_reversibility_err = ev;
    }
    assert(max_reversibility_err < 1e-9);

    std::cout << "[PASS] UNED 01_DYNAMICS_RESONANCE: "
              << "Balance, Wellenausbreitung, Energieerhaltung (max rel err=" << max_rel_energy_err
              << ") & Zeitumkehr (max err=" << max_reversibility_err << ") verifiziert.\n";
    return 0;
}
