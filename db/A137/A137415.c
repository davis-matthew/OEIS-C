/*
 * A137415  a(n) is the smallest m such that A000720(m) - A000006(m) = n.
 * https://oeis.org/A137415
 *
 * Offset:    -1    (a(-1) is the first term)
 * Keywords:  nonn, less
 * Formula:   a(n) = smallest m with A000720(m) - A000006(m) = n; found by a
 *            sieve and linear scan (first m with b(m) >= n, since b rises by
 *            at most 1 per step)
 * Range:     u8 n <= 15, u16 n <= 50, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 52 terms through n = 50 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

seq_t a(idx_t n)
{
    uint64_t limit = 1u << 16;
    for (;;) {
        unsigned char *comp = (unsigned char *)malloc((size_t)(limit + 1));
        uint64_t i, j, m, pi = 0, cnt = 0;
        if (!comp) return 0;
        memset(comp, 0, (size_t)(limit + 1));
        for (i = 2; i * i <= limit; i++)
            if (!comp[i])
                for (j = i * i; j <= limit; j += i)
                    comp[j] = 1;
        m = 0;
        for (i = 2; i <= limit; i++) {
            if (comp[i]) continue;
            /* i is the (cnt+1)-th prime */
            cnt++;
            while (m < cnt) {
                m++;
                if (m >= 2 && !comp[m]) pi++;
            }
            /* now m == cnt; compute b(m) with p_m = i */
            {
                uint64_t r = 0;
                while ((r + 1) * (r + 1) <= i) r++;
                if ((int64_t)pi - (int64_t)r >= (int64_t)n) {
                    free(comp);
                    return (seq_t)m;
                }
            }
        }
        free(comp);
        limit *= 2;
    }
}
