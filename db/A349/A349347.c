/*
 * A349347  Sum of A181988 and its Dirichlet inverse, where A181988(n) =
 *          A001511(n)*A003602(n).
 * https://oeis.org/A349347
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A181988(n) + A349346(n), where A349346 is the Dirichlet
 *            inverse of A181988; A349346(1) = 1, A349346(n) = -Sum_{d|n, d<n}
 *            A181988(n/d)*A349346(d). A181988(n) = A001511(n)*A003602(n)
 * Range:     u8 n <= 253, u16 n <= 20000, u32 n <= 20000, u64 n <= 20000,
 *            u128 n <= 20000, big n <= 15459
 * Validated: full, timeout, 15459 terms through n = 15459 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

static seq_t A349347_A181988(idx_t n) {
    idx_t v = 0;
    while ((n & 1ULL) == 0ULL) {
        n >>= 1;
        v++;
    }
    seq_t part = ((seq_t)n + 1) / 2;
    return part * (seq_t)(v + 1);
}

seq_t a(idx_t n) {
    seq_t *arr = mem_new(seq_t, (size_t)n + 1);
    idx_t i, j;
    seq_t res;
    for (i = 1; i <= n; i++) {
        if (i == 1) arr[i] = 1;
        else arr[i] = (seq_t)0 - arr[i];
        if (i * 2 <= n) {
            for (j = 2 * i; j <= n; j += i) {
                arr[j] += A349347_A181988(j / i) * arr[i];
            }
        }
    }
    res = arr[n] + A349347_A181988(n);
    mem_free(arr);
    return res;
}
