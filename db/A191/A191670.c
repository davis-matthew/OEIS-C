/*
 * A191670  Dispersion of A042968 (>1 and congruent to 1 or 2 or 3 mod 4), by
 *          antidiagonals.
 * https://oeis.org/A191670
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   D(i,j) = f^(j-1)(c(i)) with f(x) = floor((4x+3)/3) (n-th number
 *            >1 not divisible by 4), c(1)=1, c(i)=4(i-1) for i>=2; read by
 *            antidiagonals
 * Range:     u8 n <= 106, u16 n <= 563, u32 n <= 2347, u64 n <= 5050,
 *            u128 n <= 5050, big any n
 * Validated: full, pass, 5050 terms through n = 5050 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    idx_t s = 2;
    idx_t rem = n;
    while (rem > s - 1) {
        rem -= s - 1;
        s++;
    }
    idx_t i = rem;
    idx_t j = s - i;
    seq_t x = (i == 1) ? (seq_t)1 : (seq_t)4 * (seq_t)(i - 1);
    idx_t k;
    for (k = 1; k < j; k++) {
        x = (x * 4 + 3) / 3;
    }
    return x;
}
