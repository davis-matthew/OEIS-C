/*
 * A340746  Numbers in array A322744 that do not have a unique decomposition
 *          into numbers of A307002 and are not equal to A322744(n,k), n > 1,
 *          k in the sequence.
 * https://oeis.org/A340746
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   sieve. With T = A322744 and P = A307002 (the "primes" of T),
 *            count multiset factorizations of each m <= L into elements of P
 *            under T, using an unbounded-knapsack DP. Keep m with at least 2
 *            factorizations that is not T(n,k) for n>1 and k an earlier kept
 *            term. The limit doubles until n terms are found
 * Range:     u8 n <= 15, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t A340746_T(uint64_t i, uint64_t j)
{
    uint64_t p = 3 * i * j;
    if ((i & 1) && (j & 1)) return (p - (i + j - 1)) / 2;
    if (!(i & 1) && (j & 1)) return (p - i) / 2;
    if ((i & 1) && !(j & 1)) return (p - j) / 2;
    return p / 2;
}

/* lower bound of T(i,j), valid for i,j >= 1, nondecreasing in each */
static uint64_t A340746_lb(uint64_t i, uint64_t j)
{
    return (3 * i * j - i - j + 1) / 2;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    uint64_t L = 64 * (uint64_t)n + 512;
    for (;;) {
        uint8_t *comp = (uint8_t *)calloc((size_t)L + 1, 1);
        uint8_t *cnt = (uint8_t *)calloc((size_t)L + 1, 1);
        uint8_t *mark = (uint8_t *)calloc((size_t)L + 1, 1);
        if (!comp || !cnt || !mark) {
            free(comp); free(cnt); free(mark);
            return (seq_t)0;
        }
        /* sieve A307002 primes */
        for (uint64_t i = 2; A340746_lb(i, 2) <= L; ++i) {
            for (uint64_t j = 2; A340746_lb(i, j) <= L; ++j) {
                uint64_t v = A340746_T(i, j);
                if (v <= L) comp[v] = 1;
            }
        }
        /* count multiset factorizations */
        cnt[1] = 1;
        for (uint64_t p = 2; p <= L; ++p) {
            if (comp[p]) continue;
            for (uint64_t m = 1; A340746_lb(p, m) <= L; ++m) {
                if (!cnt[m]) continue;
                uint64_t v = A340746_T(p, m);
                if (v > L) continue;
                unsigned s = (unsigned)cnt[v] + cnt[m];
                cnt[v] = (uint8_t)(s > 2 ? 2 : s);
            }
        }
        idx_t count = 0;
        seq_t ans = 0;
        for (uint64_t m = 2; m <= L; ++m) {
            if (cnt[m] >= 2 && !mark[m]) {
                ++count;
                if (count == n) { ans = (seq_t)m; break; }
                for (uint64_t q = 2; A340746_lb(q, m) <= L; ++q) {
                    uint64_t v = A340746_T(q, m);
                    if (v <= L) mark[v] = 1;
                }
            }
        }
        free(comp); free(cnt); free(mark);
        if (count >= n) return ans;
        L <<= 1;
    }
}
