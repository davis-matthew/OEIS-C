/*
 * A094541  Numerator of Product_{k=0..n} ((2*k+1)/(2*k+2))^((-1)^t(k)) where
 *          t(k)=A010060(k) (Thue-Morse sequence).
 * https://oeis.org/A094541
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  frac, nonn
 * Formula:   a(n) = numerator of Prod_{k=0..n} ((2k+1)/(2k+2))^((-1)^t(k)), t = Thue-Morse (exact)
 * Range:     u8 n <= 6, u16 n <= 13, u32 n <= 23, u64 n <= 53, u128 n <= 93,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-25)
 * Helpers:   bigrat
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bigrat.h"

seq_t a(idx_t n)
{
    static br P = {{0}, {0}, 0};
    static uint64_t at = 0;                   /* P = product over k < at */
    static int started = 0;
    if (!started || (uint64_t)n + 1 < at) { br_set_i64(&P, 1, 1); at = 0; started = 1; }
    while (at <= (uint64_t)n) {
        if (__builtin_parityll(at)) br_mul_i64(&P, (int64_t)(2 * at + 2), 2 * at + 1);
        else br_mul_i64(&P, (int64_t)(2 * at + 1), 2 * at + 2);
        at++;
    }
    return br_num_seq(&P);
}
