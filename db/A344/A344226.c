/*
 * A344226  a(n) = Sum_{d|n} n^omega(d) / d.
 * https://oeis.org/A344226
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (1/n) Sum_{d|n} phi(n/d) tau(d^n), tau(d^n) = Prod (n e + 1) (exact)
 * Range:     u8 n <= 29, u16 n <= 119, u32 n <= 1049, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

static uint64_t phi(uint64_t m) { uint64_t r = m; for (uint64_t p = 2; p * p <= m; p++) if (m % p == 0) { while (m % p == 0) m /= p; r -= r / p; } if (m > 1) r -= r / m; return r; }

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    bn s = {0}, t = {0};
    bn_set_u64(&s, 0);
    for (uint64_t d = 1; d <= N; d++) {
        if (N % d) continue;
        bn_set_u64(&t, phi(N / d));
        uint64_t m = d;
        for (uint64_t p = 2; m > 1; p++) {
            if (p * p > m) p = m;
            if (m % p) continue;
            uint64_t e = 0;
            while (m % p == 0) { m /= p; e++; }
            bn_mul_u64(&t, N * e + 1);
        }
        bn_add(&s, &s, &t);
    }
    bn_divmod_u32(&s, (uint32_t)N);
    seq_t v = bn_to_seq(&s);
    bn_free(&s); bn_free(&t);
    return v;
}
