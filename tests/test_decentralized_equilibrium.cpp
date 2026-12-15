#include "uned/decentralized.hpp"
#include <cassert>
#include <cmath>
#include <cstddef>
#include <iostream>

int main() {
    using Mesh = uned::DecentralizedMesh<double>;

    // 1. Setup: 16 Knoten als Ring mit moderater Kopplung
    const std::size_t N = 16;
    Mesh mesh(N, 0.0, 0.5);
    auto ring = uned::CouplingGraph<double>::make_ring(N, 2.0);

    // Deterministischer Digest im Ausgangszustand
    const auto digest_start = mesh.state_digest();
    assert(digest_start == mesh.state_digest());
    assert(std::abs(mesh.total_capacity() - 8.0) <= 1e-12);

    // 2. Verteiltes Anfangs-Phasenmuster (moderat gestreut, nicht bereits voll synchron)
    for (std::size_t i = 0; i < N; ++i) {
        mesh.data_phases()[i] = std::sin(static_cast<double>(i) * 0.7) * 1.5;
    }
    const double initial_r = mesh.order_parameter();
    assert(initial_r >= 0.0 && initial_r <= 1.0 + 1e-12);
    assert(mesh.state_digest() != digest_start);

    // 3. Dezentrale Synchronisation ohne zentrale Instanz
    const double dt = 0.02;
    for (int step = 0; step < 1500; ++step) {
        mesh.step_synchronization(ring, dt);
        const double r = mesh.order_parameter();
        assert(r >= -1e-12 && r <= 1.0 + 1e-12);
    }

    const double final_r = mesh.order_parameter();
    assert(final_r > initial_r);
    assert(final_r > 0.9);

    // 4. Flexible Kapazitaetsanpassung pruefen
    mesh.set_capacity(0, 0.1);
    assert(std::abs(mesh.total_capacity() - 7.6) <= 1e-12);

    std::cout << "[PASS] UNED 03_DECENTRALIZED_EQUILIBRIUM: "
              << "Kohaerenz gestiegen (" << initial_r << " -> " << final_r
              << "), Kapazitaetsbilanz & Digest verifiziert.\n";
    return 0;
}
