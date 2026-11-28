/*
 * A292261  The 3-adic valuation of A245612(n).
 * https://oeis.org/A292261
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A007949(A245612(n)), where A245612(n) =
 *            A048673(A163511(n)) = (P+1)/2 with P = p(r+1) * Prod_{i=1..r}
 *            p(i+1)^(e_i), r = popcount(n), e_i = gap before i-th set bit of
 *            n; computed modulo 3^40 (2 is invertible mod 3, so v3((P+1)/2) =
 *            v3(P+1)). a(0) = 0
 * Range:     u8 n <= 16384, u16 n <= 16384, u32 n <= 16384, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16385 terms through n = 16384 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

typedef unsigned __int128 A292261_u128;

static uint64_t A292261_mulmod(uint64_t a, uint64_t b, uint64_t m)
{
    return (uint64_t)(((A292261_u128)a * b) % m);
}

static uint64_t A292261_powmod(uint64_t b, uint64_t e, uint64_t m)
{
    uint64_t r = 1 % m;
    b %= m;
    while (e) {
        if (e & 1) r = A292261_mulmod(r, b, m);
        b = A292261_mulmod(b, b, m);
        e >>= 1;
    }
    return r;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;

    const int K = 40;
    uint64_t M = 1;
    for (int i = 0; i < K; ++i) M *= 3;

    uint32_t pr[70];
    int cnt = 0;
    for (uint32_t c = 2; cnt < 67; ++c) {
        bool ok = true;
        for (uint32_t d = 2; d * d <= c; ++d) {
            if (c % d == 0) { ok = false; break; }
        }
        if (ok) pr[++cnt] = c;
    }

    int r = 0;
    idx_t prev = 0, bitpos = 1, tmp = n;
    uint64_t prod = 1;
    while (tmp) {
        if (tmp & 1) {
            ++r;
            idx_t e = bitpos - prev - 1;
            prod = A292261_mulmod(prod, A292261_powmod(pr[r + 1], (uint64_t)e, M), M);
            prev = bitpos;
        }
        ++bitpos;
        tmp >>= 1;
    }
    prod = A292261_mulmod(prod, pr[r + 1], M);

    uint64_t x = (prod + 1) % M;
    if (x == 0) return (seq_t)K;
    int v = 0;
    while (x % 3 == 0) { ++v; x /= 3; }
    return (seq_t)v;
}
