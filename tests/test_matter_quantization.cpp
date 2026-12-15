#include "uned/dynamics.hpp"
#include "uned/nonlinear_solitons.hpp"
#include <cassert>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <numeric>
#include <vector>

int main() {
    using NL = uned::NonlinearFieldEngine<double>;

    // =========================================================================
    // Test 1: Ruhendes vs. bewegtes Sine-Gordon-Soliton (Relativistische Energie & Masse)
    // =========================================================================
    const std::size_t N = 120;
    const double K = 4.0;          // Emergente Grenzgeschwindigkeit c = sqrt(4) = 2.0
    const double c = std::sqrt(K);
    const double m = 0.5;          // Massenparameter -> theoretische Ruheenergie E0 = 8 * m * c = 8.0
    auto chain = uned::CouplingGraph<double>::make_chain(N, K);

    uned::Field<double> rest_soliton(N);
    NL::init_sine_gordon_kink(rest_soliton, K, m, 60.0, 0.0, +1);
    const double e_rest = NL::sine_gordon_energy(rest_soliton, chain, m);
    const double e_theory_rest = 8.0 * m * c;
    assert(std::abs(e_rest - e_theory_rest) / e_theory_rest < 0.02);

    // Bewegtes Soliton mit u = 0.5 * c = 1.0 -> Lorentz-Faktor gamma = 1 / sqrt(0.75) ~ 1.1547
    const double u = 0.5 * c;
    const double gamma = 1.0 / std::sqrt(1.0 - (u * u) / (c * c));
    uned::Field<double> moving_soliton(N);
    NL::init_sine_gordon_kink(moving_soliton, K, m, 30.0, u, +1);
    const double e_moving = NL::sine_gordon_energy(moving_soliton, chain, m);
    const double expected_ratio = gamma;
    const double measured_ratio = e_moving / e_rest;
    assert(std::abs(measured_ratio - expected_ratio) < 0.02);

    // =========================================================================
    // Test 2: Stabilitaet, Transport, Energieerhaltung, IPR & topologische Ladung
    // =========================================================================
    const double q_start = NL::topological_charge(moving_soliton);
    assert(std::abs(q_start - 1.0) < 1e-3);

    const auto dens_start = NL::sine_gordon_energy_density(moving_soliton, chain, m);
    const double com_start = NL::energy_center_of_mass(dens_start);
    const double ipr_start = NL::localization_ipr(dens_start);
    assert(ipr_start > 5.0 / static_cast<double>(N)); // Stark lokalisiert

    std::vector<double> scratch;
    const double dt = 0.01;
    const int steps = 4000; // Gesamtzeit T = 40.0 -> erwartete Bewegung ~ u * T = 40 Knoten
    double max_rel_err = 0.0;

    for (int s = 0; s < steps; ++s) {
        NL::step_sine_gordon(moving_soliton, chain, m, dt, scratch);
        const double e_now = NL::sine_gordon_energy(moving_soliton, chain, m);
        const double rel_err = std::abs(e_now - e_moving) / e_moving;
        if (rel_err > max_rel_err) max_rel_err = rel_err;
        assert(rel_err < 1e-3);
    }

    const auto dens_end = NL::sine_gordon_energy_density(moving_soliton, chain, m);
    const double com_end = NL::energy_center_of_mass(dens_end);
    const double ipr_end = NL::localization_ipr(dens_end);
    const double q_end = NL::topological_charge(moving_soliton);

    // Soliton hat sich kontrolliert bewegt (~40 Knoten), blieb aber kompakt und topologisch erhalten
    const double traveled = com_end - com_start;
    assert(traveled > 35.0 && traveled < 45.0);
    assert(std::abs(ipr_end - ipr_start) / ipr_start < 0.10);
    assert(std::abs(q_end - 1.0) < 1e-3);

    // =========================================================================
    // Test 3: Diskrete Moden-Quantisierung & Parseval-Energie auf geschlossenem Ring
    // =========================================================================
    const std::size_t M = 32;
    const double omega_0 = 0.5;
    const double ring_k = 2.0;
    uned::Field<double> ring_field(M, omega_0);
    auto ring = uned::CouplingGraph<double>::make_ring(M, ring_k);

    // Reine Mode k = 3 anregen
    const std::size_t target_k = 3;
    for (std::size_t j = 0; j < M; ++j) {
        ring_field.data_x()[j] = std::cos(2.0 * NL::pi() * static_cast<double>(target_k * j) / static_cast<double>(M));
    }

    const double total_ring_e = uned::ResonanceEngine<double>::coupled_energy(ring_field, ring);
    const auto mode_e = NL::ring_mode_energies(ring_field, omega_0, ring_k);
    const double sum_mode_e = std::accumulate(mode_e.begin(), mode_e.end(), 0.0);

    // Parseval: Summe der diskreten Moden-Energien == gekoppelte Gesamtenergie
    assert(std::abs(sum_mode_e - total_ring_e) < 1e-10);
    // Energie steckt ausschliesslich im konjugierten Paar (k=3, k=M-3)
    const double pair_e = mode_e[target_k] + mode_e[M - target_k];
    assert(std::abs(pair_e - total_ring_e) < 1e-10);

    std::cout << "[PASS] UNED 05_MATTER_QUANTIZATION: Soliton-Transport (dx=" << traveled
              << "), Lorentz-Ratio (" << measured_ratio << " ~ " << expected_ratio
              << "), Q=" << q_end << ", IPR=" << ipr_end
              << " & Moden-Quantisierung verifiziert.\n";
    return 0;
}
