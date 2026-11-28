/*
 * A096590  Main diagonal of square array A096589.
 * https://oeis.org/A096590
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n,n), where T is the symmetric array A096589: T(n,0) =
 *            1, T(n,k) = Sum_{j=0..k} T(k-j,j)*T(n-k,j) for n >= k, T(n,k) =
 *            T(k,n); a(0) = 1
 * Range:     u8 n <= 9, u16 n <= 20, u32 n <= 35, u64 n <= 35, u128 n <= 35,
 *            big any n
 * Validated: partial, pass, 36 terms through n = 35 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A096590_tab = NULL;
static size_t A096590_N = 0;

static void A096590_build(size_t N)
{
    seq_t *t = mem_new(seq_t, N * N);
    for (size_t r = 0; r < N; ++r) {
        for (size_t k = 0; k <= r; ++k) {
            seq_t v;
            if (k == 0) {
                v = (seq_t)1;
            } else {
                v = (seq_t)0;
                for (size_t j = 0; j <= k; ++j) {
                    v += t[(k - j) * N + j] * t[(r - k) * N + j];
                }
            }
            t[r * N + k] = v;
            t[k * N + r] = v;
        }
    }
    if (A096590_tab) mem_free(A096590_tab);
    A096590_tab = t;
    A096590_N = N;
}

seq_t a(idx_t n)
{
    size_t need = (size_t)n + 1;
    if (need > A096590_N) {
        size_t N = need;
        if (N < 2 * A096590_N && 2 * A096590_N <= 200) N = 2 * A096590_N;
        if (N < 16) N = 16;
        A096590_build(N);
    }
    return A096590_tab[(size_t)n * A096590_N + (size_t)n];
}
