/*
 * A026271  a(n) = sum of the numbers between the two n's in A026242.
 * https://oeis.org/A026271
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=L(n)+1..U(n)-1} A026242(k), where L(n) =
 *            A000201(n) and U(n) = A001950(n) = L(n) + n are the positions of
 *            the two n's in A026242. The lower and upper Wythoff sequences
 *            are built with a sieve
 * Range:     u8 n <= 15, u16 n <= 45, u32 n <= 45, u64 n <= 45, u128 n <= 45,
 *            big any n
 * Validated: partial, pass, 45 terms through n = 45 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>

seq_t a(idx_t n)
{
    size_t sz = (size_t)(5 * n + 20);
    uint64_t *idx_of = (uint64_t *)calloc(sz, sizeof(uint64_t));
    unsigned char *used = (unsigned char *)calloc(sz, 1);
    idx_t last = 0, lo = 0, hi = 0;

    /* Assign A026242 values to every position below sz.
       The lower numbers L(i) are the smallest positions not used yet.
       Each U(i) = L(i) + i. */
    for (idx_t i = 1; ; ++i) {
        idx_t cand = last + 1;
        while (cand < sz && used[cand]) ++cand;
        if (cand >= sz) break;
        last = cand;
        used[cand] = 1;
        idx_of[cand] = i;
        idx_t u = cand + i;
        if (u < sz) {
            used[u] = 1;
            idx_of[u] = i;
        }
        if (i == n) {
            lo = cand;
            hi = u;
        }
    }

    seq_t s = 0;
    for (idx_t p = lo + 1; p < hi; ++p) {
        s += (seq_t)idx_of[p];
    }
    free(idx_of);
    free(used);
    return s;
}
