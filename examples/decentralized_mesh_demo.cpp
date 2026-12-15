#include "uned/decentralized.hpp"
#include <cmath>
#include <iomanip>
#include <iostream>

int main() {
    using Mesh = uned::DecentralizedMesh<double>;

    const std::size_t N = 24;
    Mesh mesh(N, 0.0, 0.6);
    auto ring = uned::CouplingGraph<double>::make_ring(N, 2.5);

    // Phasen ueber das Netzwerk verteilen
    for (std::size_t i = 0; i < N; ++i) {
        mesh.data_phases()[i] = std::sin(static_cast<double>(i) * 0.7) * 1.5;
    }

    std::cout << "UNED // 03 Dezentrale Synchronisations-Demo (N=" << N << ", ohne Zentrale)\n";
    std::cout << "Ordnungsparameter R in [0..1]: 0 = verteilt/unabhaengig, 1 = voll synchronisiert\n";
    std::cout << "--------------------------------------------------------------------------\n";

    const double dt = 0.02;
    for (int step = 0; step <= 1000; ++step) {
        if (step % 200 == 0) {
            const double r = mesh.order_parameter();
            const int bars = static_cast<int>(std::round(r * 30.0));
            std::string meter(30, '.');
            for (int b = 0; b < bars && b < 30; ++b) {
                meter[b] = '#';
            }
            std::cout << "t=" << std::setw(5) << std::fixed << std::setprecision(2) << (step * dt)
                      << " | R=" << std::setprecision(4) << r
                      << " | [" << meter << "]"
                      << " | C_sum=" << std::setprecision(2) << mesh.total_capacity()
                      << " | Digest=0x" << std::hex << std::setw(16) << std::setfill('0')
                      << mesh.state_digest() << std::dec << std::setfill(' ') << "\n";
        }
        mesh.step_synchronization(ring, dt);
    }

    return 0;
}
