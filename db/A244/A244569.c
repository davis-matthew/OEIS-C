/*
 * A244569  Number of values s such that n is in the trajectory of the
 *          'Reverse and Add!' sequence starting with s.
 * https://oeis.org/A244569
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(n) = 1 + sum of a(s) over the s with s + reverse(s) = n, filled
 *            for all n <= N in increasing order
 * Range:     u8 n <= 12220, u16 n <= 20000, u32 n <= 20000, u64 n <= 20000,
 *            u128 n <= 20000, big any n
 * Validated: full, pass, 20001 terms through n = 20000 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

/* f(s) = s + reverse(s) > s for s >= 1, so the seeds reaching x are x itself
   and the seeds of every s with f(s) = x: cnt(x) = 1 + sum_{f(s)=x} cnt(s),
   filled in increasing x for all x <= N in one pass. (The old digit-
   backtracking search for preimages missed some, e.g. a(202) = 4 from
   100 -> 101 -> 202 and 200 -> 202.) */
static uint64_t *A244569_cnt = NULL;
static uint64_t A244569_N = 0;

static uint64_t A244569_rev(uint64_t x)
{
    uint64_t r = 0;
    while (x) { r = r * 10 + x % 10; x /= 10; }
    return r;
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n, s;
    if (m < 1) return (seq_t)1;             /* a(0) = 1: 0 reaches only itself */
    if (m > A244569_N) {
        uint64_t N = A244569_N ? 2 * A244569_N : 32768;
        while (N < m) N *= 2;
        free(A244569_cnt);
        A244569_cnt = (uint64_t *)calloc(N + 1, sizeof(uint64_t));
        if (!A244569_cnt) exit(EXIT_FAILURE);
        for (s = 1; s <= N; s++) A244569_cnt[s] = 1;
        for (s = 1; s <= N; s++) {                /* cnt[s] is final here */
            uint64_t f = s + A244569_rev(s);
            if (f <= N) A244569_cnt[f] += A244569_cnt[s];
        }
        A244569_N = N;
    }
    return (seq_t)A244569_cnt[m];
}
