/*
 * A174811  A (100,-196) Somos 4 sequence.
 * https://oeis.org/A174811
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = (100*a(n-1)*a(n-3) - 196*a(n-2)^2)/a(n-4), a(0..3) = 1, 3, 26, 836
 * Range:     u8 n <= 2, u16 n <= 3, u32 n <= 5, u64 n <= 8, u128 n <= 9,
 *            big any n
 * Validated: full, pass, 61 terms through n = 60 (2026-11-25)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include "../utils/mem.h"

#ifdef __cplusplus
/* big build: exact recurrence, terms cached */
seq_t a(idx_t n)
{
    static seq_t *c = NULL;
    static size_t len = 0, cap = 0;
    if (!c) {
        cap = 64;
        c = mem_new(seq_t, cap);
        c[0] = 1; c[1] = 3; c[2] = 26; c[3] = 836;
        len = 4;
    }
    while (len <= (size_t)n) {
        if (len == cap) { c = mem_resize(seq_t, c, 2 * cap); cap *= 2; }
        size_t i = len;
        c[i] = ((seq_t)100 * c[i - 1] * c[i - 3] - (seq_t)196 * c[i - 2] * c[i - 2]) / c[i - 4];
        len++;
    }
    return c[n];
}
#else
/* fixed widths: the terms grow doubly exponentially; all terms that fit in
   128 bits (n <= 9) are produced exactly in signed 128-bit arithmetic with
   numerators checked for overflow; later terms do not fit any fixed width. */
seq_t a(idx_t n)
{
    __int128 c[16] = {1, 3, 26, 836};
    if (n <= 3) return (seq_t)c[n];
    for (idx_t i = 4; i <= n && i < 16; i++) {
        __int128 x, y;
        if (__builtin_mul_overflow(c[i - 1], c[i - 3], &x) || __builtin_mul_overflow(x, (__int128)100, &x) ||
            __builtin_mul_overflow(c[i - 2], c[i - 2], &y) || __builtin_mul_overflow(y, (__int128)196, &y))
            return 0;                    /* term too large for 128 bits */
        c[i] = (x - y) / c[i - 4];
        if (i == n) return (seq_t)c[i];
    }
    return 0;
}
#endif
