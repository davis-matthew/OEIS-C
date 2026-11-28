/*
 * A173894  a(n) = ceiling(A029826(n)/2).
 * https://oeis.org/A173894
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = ceiling(A029826(n)/2), where A029826(n) = -A029826(n-1) +
 *            A029826(n-3) + A029826(n-4) + A029826(n-5) + A029826(n-6) +
 *            A029826(n-7) - A029826(n-9) - A029826(n-10), with A029826(0..9)
 *            = 1,-1,1,0,0,1,0,1,0,1. A029826(n) is never stored directly,
 *            because it can be larger than a(n) and overflow...
 * Range:     u8 n <= 49, u16 n <= 83, u32 n <= 151, u64 n <= 288,
 *            u128 n <= 561, big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    static const int ginit[10] = {1, 0, 1, 1, 1, 1, 1, 1, 1, 1};
    static const int rinit[10] = {1, 1, 1, 0, 0, 1, 0, 1, 0, 1};
    size_t N = (size_t)n;
    size_t cap = N + 1 < 10 ? 10 : N + 1;
    seq_t *g = mem_new(seq_t, cap);
    int *r = (int *)malloc(cap * sizeof(int));
    for (size_t i = 0; i < 10; ++i) { g[i] = (seq_t)ginit[i]; r[i] = rinit[i]; }
    for (size_t i = 10; i <= N; ++i) {
        int s = -r[i-1] + r[i-3] + r[i-4] + r[i-5] + r[i-6] + r[i-7] - r[i-9] - r[i-10];
        int ri = ((s % 2) + 2) % 2;
        int carry = (s - ri) / 2;
        r[i] = ri;
        seq_t p = g[i-3] + g[i-4] + g[i-5] + g[i-6] + g[i-7];
        seq_t q = g[i-1] + g[i-9] + g[i-10] + 1;
        if (carry > 0) p += (seq_t)carry;
        else if (carry < 0) q += (seq_t)(-carry);
        g[i] = p - q;
    }
    seq_t res = g[N] + (seq_t)r[N];
    res -= 1;
    mem_free(g);
    free(r);
    return res;
}
