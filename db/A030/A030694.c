/*
 * A030694  Square root of A030693.
 * https://oeis.org/A030694
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = sqrt(A030693(n)); A030693(n) is the least square t^2 >
 *            n^3 whose decimal expansion starts with n^3. Found by a search
 *            over the number m of appended digits, taking t =
 *            ceil(sqrt(n^3*10^m)) and checking t^2 < (n^3+1)*10^m
 * Range:     u8 n <= 2, u16 n <= 6, u32 n <= 34, u64 n <= 38, u128 n <= 38,
 *            big any n
 * Validated: partial, pass, 38 terms through n = 38 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* SHARED_HELPER: floor integer square root over seq_t (bitwise, overflow-free) */
static seq_t A030694_isqrt(seq_t x)
{
    seq_t res = 0;
    seq_t bit = 1;
    if (x == 0) return 0;
    while (bit <= (x >> 2))
        bit <<= 2;
    while (bit != 0) {
        if (x >= res + bit) {
            x -= res + bit;
            res = (res >> 1) + bit;
        } else {
            res >>= 1;
        }
        bit >>= 2;
    }
    return res;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    seq_t cube = (seq_t)n;
    cube = cube * (seq_t)n * (seq_t)n;

    seq_t pow10 = 10;
    while (1) {
        seq_t lower = cube * pow10;
        seq_t s = A030694_isqrt(lower);
        if (s * s < lower) ++s;
        seq_t diff = s * s - lower;
        if (diff < pow10)
            return s;
        seq_t next = pow10 * 10;
        if (next / 10 != pow10)
            return 0; /* overflow: value does not fit */
        pow10 = next;
    }
}
