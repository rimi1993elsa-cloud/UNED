#include "uned/zero_state.hpp"
#include <cassert>
#include <cstddef>
#include <iostream>

template <typename T>
void run_suite(T epsilon) {
    const std::size_t dimensions[] = {1, 2, 7, 16, 128, 1024, 16384};

    for (std::size_t n : dimensions) {
        uned::Field<T> field(n);

        assert(field.size() == n);
        assert(field.verify_zero_invariants(epsilon));

        field.data_x()[0] = static_cast<T>(42.0);
        field.data_v()[0] = static_cast<T>(-3.14);
        assert(!field.verify_zero_invariants(epsilon));

        field.reset_to_zero();
        assert(field.verify_zero_invariants(epsilon));
    }
}

int main() {
    run_suite<float>(1e-5f);
    run_suite<double>(1e-12);
    run_suite<long double>(1e-15L);

    std::cout << "[PASS] UNED 00_ZERO_FOUNDATION: Alle Invarianten verifiziert.\n";
    return 0;
}
