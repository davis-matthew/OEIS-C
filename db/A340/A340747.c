/*
 * A340747  Numbers in array A322744 that do not have a unique decomposition
 *          into numbers of A307002.
 * https://oeis.org/A340747
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search/sieve. Primes = A307002 (numbers >1 not T(i,j), i,j>1,
 *            T=A322744). Count multiset factorizations of m into primes via
 *            unbounded-knapsack DP over the product T; a(n) = n-th m with at
 *            least 2 factorizations
 * Range:     u8 n <= 25, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static idx_t A340747_T(idx_t i, idx_t j)
{
    idx_t sub;
    if ((i & 1) == 0)
        sub = (j & 1) ? i : 0;
    else
        sub = (j & 1) ? (i + j - 1) : j;
    return (3 * i * j - sub) / 2;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    idx_t limit = 16 * n + 256;
    for (;;) {
        uint8_t *rep = (uint8_t *)calloc((size_t)limit + 1, 1);
        uint8_t *cnt = (uint8_t *)calloc((size_t)limit + 1, 1);
        if (!rep || !cnt) { free(rep); free(cnt); return (seq_t)0; }
        for (idx_t i = 2; ; ++i) {
            if (A340747_T(i, 2) > limit) break;
            for (idx_t j = 2; ; ++j) {
                idx_t v = A340747_T(i, j);
                if (v > limit) break;
                rep[v] = 1;
            }
        }
        cnt[1] = 1;
        for (idx_t p = 2; p <= limit; ++p) {
            if (rep[p]) continue;
            for (idx_t m = 1; m <= limit; ++m) {
                idx_t t = A340747_T(p, m);
                if (t > limit) break;
                if (cnt[m]) {
                    unsigned s = (unsigned)cnt[t] + cnt[m];
                    cnt[t] = (uint8_t)(s > 2 ? 2 : s);
                }
            }
        }
        idx_t count = 0;
        seq_t ans = 0;
        for (idx_t v = 2; v <= limit; ++v) {
            if (cnt[v] >= 2) {
                ++count;
                if (count == n) { ans = (seq_t)v; break; }
            }
        }
        free(rep);
        free(cnt);
        if (count >= n) return ans;
        limit <<= 1;
    }
}
