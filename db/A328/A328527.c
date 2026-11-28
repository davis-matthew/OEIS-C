/*
 * A328527  G.f. = Phi^2, where Phi = g.f. for A028930.
 * https://oeis.org/A328527
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} t(k)*t(n-k), where t(k) = A028930(k) =
 *            #{(x,y) in Z^2 : 2x^2 + x*y + 3y^2 = k}
 * Range:     u8 n <= 95, u16 n <= 5000, u32 n <= 5000, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 5001 terms through n = 5000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    long long N = (long long)n;
    seq_t *t = mem_new(seq_t, (size_t)N + 1);

    long long xlim = 0;
    while (23LL * xlim * xlim <= 12LL * N) xlim++;
    long long ylim = 0;
    while (23LL * ylim * ylim <= 8LL * N) ylim++;

    for (long long y = -ylim; y <= ylim; ++y) {
        for (long long x = -xlim; x <= xlim; ++x) {
            long long v = 2LL * x * x + x * y + 3LL * y * y;
            if (v >= 0 && v <= N) t[v] += 1;
        }
    }

    seq_t s = 0;
    for (long long k = 0; k <= N; ++k) {
        s += t[k] * t[N - k];
    }

    mem_free(t);
    return s;
}
