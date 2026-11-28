/*
 * A092177  a(n) = position of first occurrence of n in A093578. I.e.,
 *          A093578(a(n)) = n and a(n) is the smallest number for which that
 *          is true.
 * https://oeis.org/A092177
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = least m with A093578(m) = n; A093578(m) = number of sets
 *            of positive integers {k_i} with m = Sum T(k_i), T(k)=k(k+1)/2,
 *            k_{i+1} >= 2*k_i (A093578(0)=1). Computed by a doubling search
 *            over m
 * Range:     u8 n <= 4, u16 n <= 44, u32 n <= 44, u64 n <= 44, u128 n <= 44,
 *            big any n
 * Validated: partial, pass, 45 terms through n = 44 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>

static void A092177_dfs(size_t idx, size_t sum, size_t kmax, size_t nmax, uint32_t *cnt)
{
    for (size_t i = idx; i <= kmax; ++i) {
        size_t ns = sum + i * (i + 1) / 2;
        if (ns > nmax) break;
        ++cnt[ns];
        A092177_dfs(2 * i, ns, kmax, nmax, cnt);
    }
}

seq_t a(idx_t n)
{
    size_t limit = 1024;
    const size_t cap = (size_t)1 << 27;
    while (1) {
        size_t kmax = 1;
        while ((kmax + 1) * (kmax + 2) / 2 <= limit) ++kmax;
        uint32_t *cnt = (uint32_t *)calloc(limit + 1, sizeof(uint32_t));
        if (!cnt) return 0;
        A092177_dfs(1, 0, kmax, limit, cnt);
        cnt[0] = 1;
        for (size_t m = 0; m <= limit; ++m) {
            if ((idx_t)cnt[m] == n) {
                free(cnt);
                return (seq_t)m;
            }
        }
        free(cnt);
        if (limit >= cap) return 0;
        limit *= 2;
    }
}
