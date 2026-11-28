/*
 * A189634  Positions of 1 in A189632; complement of A189633.
 * https://oeis.org/A189634
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 3n if A189632(n) = 0, else 3n-2 (each block of the
 *            morphism 0->001, 1->100 holds exactly one 1)
 * Range:     u8 n <= 81, u16 n <= 81, u32 n <= 81, u64 n <= 81, u128 n <= 81,
 *            big any n
 * Validated: partial, pass, 81 terms through n = 81 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A189634_A189632_a(idx_t n)
{
    if (n == 1)
        return 0;
    if (n % 3 == 2)
        return 0;
    if (n % 3 == 0) {
        idx_t k = n / 3;
        return 1 - A189634_A189632_a(k);
    }
    idx_t k = (n + 2) / 3;
    return A189634_A189632_a(k);
}

seq_t a(idx_t n)
{
    seq_t m = (seq_t)n * 3;
    if (A189634_A189632_a(n) == 0)
        return m;
    return m - 2;
}
