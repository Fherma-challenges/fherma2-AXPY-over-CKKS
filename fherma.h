// GENERATED from axpy/axpy@1.0.0. Do not edit — `--update` rewrites it.
//
// The types your answer is written against, derived from the signature: one
// field per value parameter, per argument, per result. A tensor is typed,
// because the signature already settled what its elements are.
#pragma once

#include <cstdint>
#include <stdexcept>
#include <string>
#include <vector>

namespace fherma {

template <class T>
struct Tensor {
    std::vector<int64_t> shape;
    std::vector<T> data;          // row-major

    int64_t count() const {
        int64_t total = 1;
        for (auto d : shape) total *= d;
        return total;
    }
};

struct Point {
    uint64_t N = 0;   // uint
};

struct Inputs {
    Tensor<int16_t> x;   // tensor<N x i16>
    Tensor<int16_t> y;   // tensor<N x i16>
    int16_t a = 0;   // i16
};

struct Outputs {
    Tensor<int16_t> r;   // tensor<N x i16>
};

}  // namespace fherma

// The four functions you write are declared in solve.h.
