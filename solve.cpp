// a·x + y over CKKS: the C++ twin of the python answer.
//
// The layout is the simplest one: x in one ciphertext, y in another, slot i
// holding element i. The public scalar a never gets encrypted — it arrives
// as a plain value and multiplies the ciphertext directly.
#include <cmath>

#include "solve.h"

void* solve_init(const fherma::Point& p, CryptoContext<DCRTPoly> cc) {
    return nullptr;
}

std::vector<Plaintext> solve_encoding(CryptoContext<DCRTPoly> cc,
                                      const fherma::Inputs& inp) {
    // One packing per secret argument, slot i = element i. CKKS packs reals,
    // so the integers go in as doubles and come back out by rounding.
    std::vector<double> x(inp.x.data.begin(), inp.x.data.end());
    std::vector<double> y(inp.y.data.begin(), inp.y.data.end());
    return { cc->MakeCKKSPackedPlaintext(x), cc->MakeCKKSPackedPlaintext(y) };
}

std::vector<Ciphertext<DCRTPoly>> solve_run(
    void* state,
    CryptoContext<DCRTPoly> cc,
    const std::vector<Ciphertext<DCRTPoly>>& cts,
    int16_t a) {
    // a·x + y: a plain-scalar multiply (one level) and a ciphertext add.
    auto ax = cc->EvalMult(cts[0], static_cast<double>(a));
    return { cc->EvalAdd(ax, cts[1]) };
}

fherma::Outputs solve_decoding(const fherma::Point& p,
                               CryptoContext<DCRTPoly> cc,
                               const std::vector<Plaintext>& pts,
                               int16_t a) {
    auto values = pts[0]->GetRealPackedValue();
    fherma::Outputs out;
    out.r.shape = { static_cast<int64_t>(p.N) };
    out.r.data.reserve(p.N);
    for (size_t i = 0; i < p.N; ++i)
        out.r.data.push_back(static_cast<int16_t>(std::llround(values[i])));
    return out;
}

void solve_free(void* state) {}
