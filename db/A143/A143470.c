/*
 * A143470  Triangle read by rows, A000012 * A143316, 1 <= k <= n.
 * https://oeis.org/A143470
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   T(n,k) = 2*Sum_{i=1..floor(N/k)} phi(i) - 1, where n is the k-th
 *            entry of row N (A242114 duplicate)
 * Range:     i8 n <= 91, i16 n <= 91, i32 n <= 91, i64 n <= 91, i128 n <= 91,
 *            big any n
 * Validated: partial, pass, 91 terms through n = 91 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t *pp_pref = NULL;   /* prefix sums of phi */
static size_t pp_limit = 0;

static void pp_ensure(size_t m)
{
    if (m <= pp_limit && pp_pref) return;
    size_t cap = m < 1024 ? 1024 : m;
    if (cap < pp_limit * 2) cap = pp_limit * 2;
    uint64_t *phi = (uint64_t *)malloc((cap + 1) * sizeof(uint64_t));
    uint64_t *pref = (uint64_t *)malloc((cap + 1) * sizeof(uint64_t));
    if (!phi || !pref) { free(phi); free(pref); return; }
    for (size_t i = 0; i <= cap; ++i) phi[i] = (uint64_t)i;
    for (size_t p = 2; p <= cap; ++p) {
        if (phi[p] == p) {
            for (size_t j = p; j <= cap; j += p)
                phi[j] -= phi[j] / p;
        }
    }
    pref[0] = 0;
    for (size_t i = 1; i <= cap; ++i) pref[i] = pref[i - 1] + phi[i];
    free(phi);
    free(pp_pref);
    pp_pref = pref;
    pp_limit = cap;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    uint64_t lo = 1, hi = 4294967296ULL;
    while (lo < hi) {
        uint64_t mid = lo + ((hi - lo) >> 1);
        if (mid * (mid + 1) / 2 >= n) hi = mid;
        else lo = mid + 1;
    }
    uint64_t N = lo;
    uint64_t K = n - N * (N - 1) / 2;
    uint64_t m = N / K;
    pp_ensure((size_t)m);
    uint64_t s = pp_pref[m];
    return (seq_t)2 * (seq_t)s - (seq_t)1;
}
