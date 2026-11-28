/*
 * A342824  Number of ways n appears as a cross-polytope number (A142978).
 * https://oeis.org/A342824
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of cells (i,j), j>=2, of the table A142978 equal
 *            to n, where T(1,k)=k, T(i,1)=1,
 *            T(i,k)=T(i,k-1)+T(i-1,k-1)+T(i-1,k); computed by row-by-row
 *            search truncated at values <= n
 * Range:     u8 n <= 88, u16 n <= 88, u32 n <= 88, u64 n <= 88, u128 n <= 88,
 *            big any n
 * Validated: partial, pass, 87 terms through n = 88 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    long long N = (long long)n;
    seq_t V = (seq_t)n;
    seq_t count = 1; /* row 1: T(1,n) = n */
    long long c = 1;
    while (c * c <= N) c++;
    long long L = c + 1;
    if (L > N) L = N;
    seq_t *prev = mem_new(seq_t, (size_t)(L + 3));
    seq_t *cur = mem_new(seq_t, (size_t)(L + 3));
    long long plen = L;
    for (long long k = 1; k <= L; k++) prev[k] = (seq_t)k;
    for (long long i = 2; 2 * i <= N; i++) {
        cur[1] = 1;
        long long clen = 1;
        for (long long k = 2; k <= plen; k++) {
            seq_t v = cur[k - 1] + prev[k - 1] + prev[k];
            if (v > V) break;
            cur[k] = v;
            clen = k;
            if (v == V) count++;
        }
        seq_t *t = prev; prev = cur; cur = t;
        plen = clen;
    }
    mem_free(prev);
    mem_free(cur);
    return count;
}
