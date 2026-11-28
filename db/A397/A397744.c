/*
 * A397744  Number of assembly trees for the n-barbell graph.
 * https://oeis.org/A397744
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=0..n-1} Sum_{j=0..n-1} binomial(i+j,i) * T(n-1,i)
 *            * T(n-1,j), with T(r,k) = (2r-k)!/(2^(r-k)*(r-k)!) (A193229)
 * Range:     u8 n <= 3, u16 n <= 4, u32 n <= 6, u64 n <= 10, u128 n <= 16,
 *            big any n
 * Validated: full, pass, 100 terms through n = 100 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t A193229_T(idx_t r, idx_t k)
{
    idx_t a_val = 2 * r - k;
    idx_t b_val = r - k;
    seq_t result = 1;
    idx_t pow2_rem = b_val;
    for (idx_t i = b_val + 1; i <= a_val; ++i) {
        seq_t x = (seq_t)i;
        while (pow2_rem > 0 && (x & 1) == 0) {
            x >>= 1;
            pow2_rem--;
        }
        result *= x;
    }
    if (pow2_rem > 0)
        result >>= pow2_rem;
    return result;
}

seq_t a(idx_t n)
{
    idx_t r = n - 1;
    idx_t m = r + 1;            /* row length */
    idx_t sz = 2 * r + 1;       /* Pascal size */
    seq_t *T = mem_new(seq_t, m);
    seq_t *C = mem_new(seq_t, sz * sz);
    for (idx_t k = 0; k <= r; ++k)
        T[k] = A193229_T(r, k);
    for (idx_t i = 0; i < sz; ++i) {
        C[i * sz] = 1;
        for (idx_t j = 1; j <= i; ++j) {
            seq_t v = C[(i - 1) * sz + (j - 1)];
            if (j <= i - 1) v += C[(i - 1) * sz + j];
            C[i * sz + j] = v;
        }
    }
    seq_t total = 0;
    for (idx_t i = 0; i <= r; ++i) {
        seq_t inner = 0;
        for (idx_t j = 0; j <= r; ++j)
            inner += C[(i + j) * sz + i] * T[j];
        total += inner * T[i];
    }
    mem_free(T);
    mem_free(C);
    return total;
}
