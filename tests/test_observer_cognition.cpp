#include "uned/observer_field.hpp"
#include <cassert>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <vector>

int main() {
    using Obs = uned::ObserverEngine<double>;

    // =========================================================================
    // Test 1: Shannon-Entropie (Lokalisiertes Signal vs. Gleichverteilung)
    // =========================================================================
    {
        const std::size_t N = 16;
        uned::Field<double> localized(N, 1.0);
        localized.data_x()[0] = 2.0; // Energie nur an einem Knoten

        uned::Field<double> uniform(N, 1.0);
        for (std::size_t i = 0; i < N; ++i) {
            uniform.data_x()[i] = 1.0; // Energie gleichmaessig ueber alle Knoten verteilt
        }

        const double h_loc = Obs::normalized_entropy(Obs::local_energies(localized));
        const double h_uni = Obs::normalized_entropy(Obs::local_energies(uniform));

        assert(h_loc <= 1e-12);                  // Perfekt lokalisiert -> Entropie 0
        assert(std::abs(h_uni - 1.0) <= 1e-12);  // Maximal verteilt -> Entropie 1
    }

    // =========================================================================
    // Test 2: Wahrnehmung, Fehlerminimierung, Korrelation & strukturelles Gedaechtnis
    // =========================================================================
    const std::size_t M = 8;
    uned::Field<double> env(M, 1.0);
    uned::Field<double> obs(M, 0.2); // Beobachter startet im neutralen Zustand 0
    auto obs_graph = uned::CouplingGraph<double>::make_ring(M, 0.5);

    // Umwelt traegt ein klares, balanciertes Muster (+1 auf 0..3, -1 auf 4..7)
    for (std::size_t i = 0; i < 4; ++i) {
        env.data_x()[i] = +1.0;
        env.data_x()[i + 4] = -1.0;
    }

    uned::ObserverBoundary boundary;
    for (std::size_t i = 0; i < M; ++i) {
        boundary.pairs.push_back({i, i});
    }

    uned::PlasticityParams<double> params;
    params.learning_rate = 0.5;
    params.homeostasis_rate = 0.1;
    params.min_weight = 0.05;
    params.max_weight = 3.0;
    params.damping = 1.5;

    const double err_start = Obs::boundary_prediction_error(env, obs, boundary);
    assert(std::abs(err_start - 1.0) <= 1e-12);
    assert(Obs::memory_imprint_norm(obs_graph) <= 1e-12);

    std::vector<double> scratch;
    const double dt = 0.01;
    const double sensory_gain = 6.0;

    // Wahrnehmungs- & Lernphase
    for (int step = 0; step < 1000; ++step) {
        Obs::step_observer_perception(env, obs, obs_graph, boundary, sensory_gain, params, dt, scratch);
    }

    const double err_end = Obs::boundary_prediction_error(env, obs, boundary);
    const double corr_end = Obs::boundary_correlation(env, obs, boundary);
    const double mem_imprint = Obs::memory_imprint_norm(obs_graph);

    // Vorhersagefehler muss drastisch gesunken sein, Korrelation hoch positiv, Gedaechtnisspur vorhanden
    assert(err_end < err_start * 0.15);
    assert(corr_end > 0.95);
    assert(mem_imprint > 0.5);

    // Gleichphasige Kanten im Beobachter (z.B. 0-1) sind staerker als gegenphasige (3-4)
    const double w_inner = obs_graph.edges()[0].weight;
    const double w_bound = obs_graph.edges()[3].weight;
    assert(w_inner > w_bound);

    // Umwelt-Reiz verschwindet (Zustand 0), aber strukturelle Gedaechtnisspur bleibt kurzfristig erhalten
    env.reset_to_zero();
    for (int step = 0; step < 50; ++step) {
        Obs::step_observer_perception(env, obs, obs_graph, boundary, sensory_gain, params, dt, scratch);
    }
    const double mem_after_stimulus = Obs::memory_imprint_norm(obs_graph);
    assert(mem_after_stimulus > 0.4);

    std::cout << "[PASS] UNED 06_OBSERVER_COGNITION: Entropie, Fehlerabbau (" << err_start
              << " -> " << err_end << "), Korrelation (" << corr_end
              << ") & Gedaechtnisspur (" << mem_after_stimulus << ") verifiziert.\n";
    return 0;
}
