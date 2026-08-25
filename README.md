# AXPY over CKKS

An encrypted answer to the `axpy` kernel on FHERMA: r = a·x + y, where the
vectors x and y arrive encrypted and the scalar a is public.

```text
kernel axpy<N: uint>(
    %x: secret<tensor<N x i16>>,
    %y: secret<tensor<N x i16>>,
    %a: i16,
) -> %r: secret<tensor<N x i16>>
```

## The answer

Four functions in [solve.cpp](solve.cpp), and nothing else is the author's:

| function | what it does | measured |
| --- | --- | --- |
| `solve_init` | setup over public material | no |
| `solve_encoding` | x into one ciphertext, y into another; slot i = element i | no, reviewed |
| `solve_run` | `EvalMult(ct_x, a)` then `EvalAdd(·, ct_y)` — one level spent | **yes, only this** |
| `solve_decoding` | read the slots back, round to `i16` | no, reviewed |

The scalar `a` is public: it never gets encrypted and multiplies the
ciphertext directly. CKKS is approximate, so the integers travel as doubles
and come back by rounding — the values are bounded so the rounding is exact.

Parameters live in [config.jsonc](config.jsonc): CKKS, ring 16384,
depth 2, HEStd_128_classic. Key generation, encryption and decryption happen
in [envelope.h](envelope.h) — generated code; this repository never sees a
secret key, and at measurement the platform lays its own copy of every
generated file over the clone.

## Running it locally

```sh
fherma implementation run --bundle <axpy-bundle> --point '{"N": 1024}' --seeds 0-3
```

or inside the platform's image, the way a runner does it:

```sh
docker run --rm -v "$PWD":/solution -w /solution fherma/openfhe:1.5.1 \
    sh -c "cmake -B build && cmake --build build -j && ./build/solution <point-dir>"
```

Generated from the signature by `fherma implementation init` — `--update`
refreshes everything that is not `solve.cpp` or `config.jsonc`.
