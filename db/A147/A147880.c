/*
 * A147880  Expansion of Product_{k > 0} (1 + A005229(k)*x^k).
 * https://oeis.org/A147880
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   G.f. Product_{k>0} (1 + f(k)*x^k), f(k) = A005229(k):
 *            f(1)=f(2)=1, f(n) = f(f(n-2)) + f(n-f(n-2)); computed by O(n^2)
 *            DP over k
 * Range:     u8 n <= 13, u16 n <= 29, u32 n <= 72, u64 n <= 191,
 *            u128 n <= 535, big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A147880_poly = 0;
static idx_t A147880_len = 0; /* poly[0..len-1] valid */

seq_t a(idx_t n) {
    if (n >= A147880_len) {
        idx_t N = n + 1;
        if (N < 2 * A147880_len) N = 2 * A147880_len;
        if (N < 16) N = 16;
        uint64_t *f = (uint64_t *)malloc((size_t)(N + 2) * sizeof(uint64_t));
        if (!f) return (seq_t)0;
        f[0] = 0;
        f[1] = 1;
        f[2] = 1;
        for (idx_t k = 3; k <= N; k++) {
            uint64_t t = f[k - 2];
            f[k] = f[t] + f[k - t];
        }
        if (A147880_poly) mem_free(A147880_poly);
        A147880_poly = mem_new(seq_t, N);
        A147880_len = N;
        A147880_poly[0] = (seq_t)1;
        for (idx_t k = 1; k < N; k++) {
            seq_t c = (seq_t)f[k];
            for (idx_t j = N - 1; j >= k; j--) {
                A147880_poly[j] += c * A147880_poly[j - k];
            }
        }
        free(f);
    }
    return A147880_poly[n];
}
