/*
 * A377154  Expansion of e.g.f. exp(Sum_{k>=1} A000082(k)*x^k/k).
 * https://oeis.org/A377154
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} (n-1)!/(n-k)! * A000082(k) * a(n-k), a(0) =
 *            1 (from E.g.f. exp(Sum_{k>=1} A000082(k)*x^k/k))
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 10, u64 n <= 17, u128 n <= 29,
 *            big any n
 * Validated: full, pass, 429 terms through n = 428 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

static seq_t A000082_a(idx_t n)
{
    seq_t r = 1;
    uint64_t m = (uint64_t)n;
    uint64_t p;
    for (p = 2; p * p <= m; p += (p == 2 ? 1 : 2)) {
        if (m % p == 0) {
            int e = 0;
            while (m % p == 0) {
                m /= p;
                e++;
            }
            seq_t t = (seq_t)p + 1;
            int i;
            for (i = 0; i < 2 * e - 1; i++)
                t *= (seq_t)p;
            r *= t;
        }
    }
    if (m > 1) {
        r *= (seq_t)m * ((seq_t)m + 1);
    }
    return r;
}

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    seq_t *v = mem_new(seq_t, N + 1);
    seq_t *w = mem_new(seq_t, N + 1);
    size_t i, k;
    seq_t result;
    for (k = 1; k <= N; k++)
        w[k] = A000082_a((idx_t)k);
    v[0] = 1;
    for (i = 1; i <= N; i++) {
        seq_t sum = 0;
        seq_t c = 1; /* (i-1)!/(i-k)! */
        for (k = 1; k <= i; k++) {
            sum += c * w[k] * v[i - k];
            c *= (seq_t)(i - k);
        }
        v[i] = sum;
    }
    result = v[N];
    mem_free(v);
    mem_free(w);
    return result;
}
