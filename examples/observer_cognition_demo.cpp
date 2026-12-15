#include "uned/observer_field.hpp"
#include <cmath>
#include <iomanip>
#include <iostream>
#include <vector>

int main() {
    using Obs = uned::ObserverEngine<double>;

    const std::size_t M = 8;
    uned::Field<double> env(M, 1.0);
    uned::Field<double> obs(M, 0.2);
    auto obs_graph = uned::CouplingGraph<double>::make_ring(M, 0.5);

    // Balanciertes Umwelt-Muster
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

    std::vector<double> scratch;
    const double dt = 0.01;
    const double sensory_gain = 6.0;

    std::cout << "UNED // 06 Information, Beobachter & Kognition-Demo (M=" << M << ")\n";
    std::cout << "Beobachter startet im Zustand 0 und nimmt das Umwelt-Muster ueber Resonanz auf.\n";
    std::cout << "--------------------------------------------------------------------------\n";

    for (int step = 0; step <= 800; ++step) {
        if (step % 200 == 0) {
            const double err = Obs::boundary_prediction_error(env, obs, boundary);
            const double corr = Obs::boundary_correlation(env, obs, boundary);
            const double mem = Obs::memory_imprint_norm(obs_graph);
            const double h_obs = Obs::normalized_entropy(Obs::local_energies(obs));
            std::cout << "t=" << std::setw(4) << std::fixed << std::setprecision(2) << (step * dt)
                      << " | Fehler(eps)=" << std::setprecision(4) << err
                      << " | Korrelation=" << std::setprecision(3) << corr
                      << " | Gedaechtnis=" << std::setprecision(3) << mem
                      << " | Entropie=" << std::setprecision(3) << h_obs << "\n";
        }
        Obs::step_observer_perception(env, obs, obs_graph, boundary, sensory_gain, params, dt, scratch);
    }

    return 0;
}
