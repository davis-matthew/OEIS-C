/*
 * A118125  Difference between the even Lucky numbers (A045954) minus the odd
 *          Lucky numbers (A000959).
 * https://oeis.org/A118125
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, sign
 * Formula:   a(n) = A000959(n) - A045954(n) (sign as in the listed terms);
 *            both sequences computed by the Lucky-number sieve
 * Range:     i8 n <= 80, i16 n <= 80, i32 n <= 80, i64 n <= 80, i128 n <= 80,
 *            big any n
 * Validated: partial, pass, 80 terms through n = 80 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>

static uint64_t lucky_nth_sieve(uint64_t n, int even)
{
    uint64_t m = n * 16;
    if (m < 1000) m = 1000;
    for (;;) {
        uint64_t len = m, i, k;
        uint64_t *lk = (uint64_t *)malloc(len * sizeof(uint64_t));
        for (i = 0; i < len; i++) lk[i] = even ? 2 * (i + 1) : 2 * i + 1;
        for (k = 1; k < len; k++) {
            uint64_t step = lk[k];
            uint64_t w;
            if (step > len || step > n) break;
            w = step - 1;
            for (i = step - 1; i < len; i++) {
                if ((i + 1) % step != 0) lk[w++] = lk[i];
            }
            len = w;
        }
        if (n <= len) {
            uint64_t r = lk[n - 1];
            free(lk);
            return r;
        }
        free(lk);
        m *= 2;
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    return (seq_t)lucky_nth_sieve((uint64_t)n, 0) - (seq_t)lucky_nth_sieve((uint64_t)n, 1);
}
