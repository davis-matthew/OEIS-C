/*
 * A087502  Smallest positive integer which when written in base n is doubled
 *          when the last digit is put first.
 * https://oeis.org/A087502
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn, base
 * Formula:   for the least d >= 2 admitting a last digit x (2 <= x < n) with
 *            x (n^d - 1) == 0 (mod 2n-1), a(n) = x (n^d - 1)/(2n - 1) (exact)
 * Range:     u8 n <= 5, u16 n <= 5, u32 n <= 9, u64 n <= 14, u128 n <= 18,
 *            big any n
 * Validated: full, pass, 219 terms through n = 221 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

static uint64_t g64(uint64_t x, uint64_t y) { while (y) { uint64_t t = x % y; x = y; y = t; } return x; }

/* same search as before (x = the least admissible last digit for the first
   length d that has one), with the value formed exactly */
seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    if (N < 3) return 0;
    uint64_t T = 2 * N - 1, mp = N % T, d, x = 0;
    for (d = 2;; d++) {
        mp = (unsigned __int128)mp * N % T;
        uint64_t rem = (mp + T - 1) % T, k = T / g64(T, rem);
        if (k == 1) { x = 2; break; }
        if (k > 1 && k < N) { x = k; break; }
    }
    bn v = {0}, D = {0}, q = {0};
    bn_pow_u64(&v, N, d);
    bn_sub_u64(&v, 1);
    bn_mul_u64(&v, x);
    bn_set_u64(&D, T);
    bn_divmod(&q, NULL, &v, &D);
    seq_t r = bn_to_seq(&q);
    bn_free(&v); bn_free(&D); bn_free(&q);
    return r;
}
