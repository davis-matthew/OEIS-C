/*
 * A036992  Numbers not in A036990 nor A036991.
 * https://oeis.org/A036992
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy, base
 * Formula:   a(n) = n-th positive k such that, reading the binary expansion
 *            from the LSB, the running (ones - zeros) is sometimes > 0 and
 *            sometimes < 0; found by search
 * Range:     u8 n <= 108, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>

static bool A036992_neither(seq_t x)
{
    int d = 0;
    bool pos = false, neg = false;
    while (x > 0) {
        if ((x & 1) != 0) d++; else d--;
        if (d > 0) pos = true;
        if (d < 0) neg = true;
        x >>= 1;
    }
    return pos && neg;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    seq_t k = 0;
    for (;;) {
        k++;
        if (A036992_neither(k)) {
            count++;
            if (count == n) return k;
        }
    }
}
