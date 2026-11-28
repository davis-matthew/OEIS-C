/*
 * A191665  Dispersion of A042963 (numbers >1, congruent to 1 or 2 mod 4), by
 *          antidiagonals.
 * https://oeis.org/A191665
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   dispersion of f(x) = 2x if x odd, 2x+1 if x even (f(x) =
 *            A042963(x+1)); row r starts at the r-th number not in the range
 *            of f (1,3,4,7,8,...), then iterates f; read by antidiagonals
 *            (row k, column d+1-k)
 * Range:     u8 n <= 36, u16 n <= 136, u32 n <= 528, u64 n <= 2080,
 *            u128 n <= 5050, big any n
 * Validated: full, pass, 5050 terms through n = 5050 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t d = 1;
    idx_t rem = n;
    while (rem > d) {
        rem -= d;
        d++;
    }
    idx_t row = rem;
    idx_t col = d + 1 - rem;

    seq_t x;
    if (row == 1) x = 1;
    else if ((row & 1) == 0) x = (seq_t)2 * (seq_t)row - 1;
    else x = (seq_t)2 * (seq_t)row - 2;

    for (idx_t i = 1; i < col; i++) {
        if (x & 1) x = x * 2;
        else x = x * 2 + 1;
    }
    return x;
}
