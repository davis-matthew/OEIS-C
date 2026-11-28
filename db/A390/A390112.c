/*
 * A390112  Smallest exponent b >= 2 such that the absolute value of the
 *          alternating 3-digit block sum of n^b equals n; 0 if none.
 * https://oeis.org/A390112
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = least b >= 2 with S_3(n^b) = n, S_3 = |alternating sum of base-1000
 *            digits|; 0 for n = 1000^k, k >= 1 (S_3(1000^b) = 1); no bound on b otherwise
 * Range:     u8 n <= 1, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    if (N == 0) return 2;                         /* 0^2 = 0 */
    {   uint64_t t = N;                           /* powers 1000^k, k >= 1: never */
        while (t % 1000 == 0) t /= 1000;
        if (t == 1 && N > 1) return 0; }
    size_t cap = 64, len = 0;
    uint32_t *d = (uint32_t *)malloc(cap * sizeof(uint32_t));
    for (uint64_t t = N; t; t /= 1000) d[len++] = (uint32_t)(t % 1000);
    for (uint64_t b = 1;; b++) {
        if (b >= 2) {
            int64_t s = 0;
            for (size_t i = 0; i < len; i++) s += (i & 1) ? -(int64_t)d[i] : (int64_t)d[i];
            if ((uint64_t)(s < 0 ? -s : s) == N) { free(d); return (seq_t)b; }
        }
        uint64_t c = 0;                           /* d *= N */
        for (size_t i = 0; i < len; i++) { c += (uint64_t)d[i] * N; d[i] = (uint32_t)(c % 1000); c /= 1000; }
        while (c) {
            if (len == cap) { cap *= 2; d = (uint32_t *)realloc(d, cap * sizeof(uint32_t)); }
            d[len++] = (uint32_t)(c % 1000); c /= 1000;
        }
    }
}
