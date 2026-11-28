/*
 * A379404  Rectangular array, by descending antidiagonals: the Type 2
 *          runlength index array of A039702 (primes mod 4); see Comments.
 * https://oeis.org/A379404
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   Type 2 runlength index array of A039702 (primes mod 4), read by
 *            descending antidiagonals. Computed by simulation: repeatedly
 *            take the indices of the last terms of runs of equal values; the
 *            other indices form the remaining subsequence for the next row
 * Range:     u8 n <= 43, u16 n <= 61, u32 n <= 61, u64 n <= 61, u128 n <= 61,
 *            big any n
 * Validated: partial, pass, 61 terms through n = 61 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static bool try_get(uint64_t r, uint64_t c, uint64_t limit, uint64_t *result)
{
    uint8_t *comp = (uint8_t *)calloc((size_t)limit + 1, 1);
    uint8_t *val = (uint8_t *)malloc((size_t)limit / 2 + 16);
    uint32_t *cur = (uint32_t *)malloc(((size_t)limit / 2 + 16) * sizeof(uint32_t));
    if (!comp || !val || !cur) abort();
    size_t m = 0;
    for (uint64_t i = 2; i <= limit; i++) {
        if (comp[i]) continue;
        for (uint64_t j = i * i; j <= limit; j += i) comp[j] = 1;
        m++;
        val[m] = (uint8_t)(i % 4);
        cur[m - 1] = (uint32_t)m;
    }
    bool ok = false;
    for (uint64_t pass = 1; pass <= r && m > 0; pass++) {
        /* start of trailing run (status unknown) */
        size_t t = m - 1;
        while (t > 0 && val[cur[t - 1]] == val[cur[m - 1]]) t--;
        size_t w = 0;
        uint64_t emitted = 0;
        for (size_t j = 0; j < t; j++) {
            /* j < t <= m-1 so j+1 exists */
            if (val[cur[j]] != val[cur[j + 1]]) {
                emitted++;
                if (pass == r && emitted == c) {
                    *result = cur[j];
                    ok = true;
                    break;
                }
            } else {
                cur[w++] = cur[j];
            }
        }
        if (ok || pass == r) break;
        m = w;
    }
    free(comp);
    free(val);
    free(cur);
    return ok;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    uint64_t d = 1;
    while ((uint64_t)d * (d + 1) / 2 < (uint64_t)n) d++;
    uint64_t k = (uint64_t)n - d * (d - 1) / 2;
    uint64_t r = k, c = d + 1 - k;
    uint64_t limit = 1 << 12, res = 0;
    while (!try_get(r, c, limit, &res)) limit *= 2;
    return (seq_t)res;
}
