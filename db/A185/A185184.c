/*
 * A185184  Steps of the Hare in each tied Hare and Tortoise race of length n.
 * https://oeis.org/A185184
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy, tabf
 * Formula:   row n lists, for each composition of n in reverse lex order
 *            (A066099), each part p as (p-1) zeros followed by p; row n has
 *            n*2^(n-1) terms
 * Range:     u8 n <= 134, u16 n <= 134, u32 n <= 134, u64 n <= 134,
 *            u128 n <= 134, big any n
 * Validated: partial, pass, 134 terms through n = 134 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    idx_t off = n - 1;
    idx_t r = 1;
    while (1) {
        idx_t T = r << (r - 1);
        if (off < T) break;
        off -= T;
        ++r;
    }
    idx_t comp = off / r;
    idx_t j = off % r;
    idx_t start = 0;
    for (idx_t p = 1; p <= j; ++p) {
        if ((comp >> (r - 1 - p)) & 1) start = p;
    }
    int is_end = 0;
    if (j == r - 1) is_end = 1;
    else if ((comp >> (r - 1 - (j + 1))) & 1) is_end = 1;
    if (!is_end) return 0;
    return (seq_t)(j + 1 - start);
}
