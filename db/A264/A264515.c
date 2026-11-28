/*
 * A264515  Number of (n+1)X(3+1) arrays of permutations of 0..n*4+3 with each
 *          element having directed index change -1,0 0,2 -1,-2 or 1,0.
 * https://oeis.org/A264515
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A264507(n)^2, where A264507(n) = 2*b(n-1) + b(n-2) -
 *            3*b(n-3) + b(n-4) + 2*b(n-5) - b(n-6), b(1)=1, b(2)=1, b(3)=3,
 *            b(4)=6, b(5)=12, b(6)=24 (conjectured)
 * Range:     u8 n <= 5, u16 n <= 9, u32 n <= 17, u64 n <= 34, u128 n <= 67,
 *            big any n
 * Validated: full, pass, 210 terms through n = 210 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A264507_a(idx_t n)
{
    seq_t b[6];
    b[0] = 1; b[1] = 1; b[2] = 3; b[3] = 6; b[4] = 12; b[5] = 24;
    if (n < 1) return 0;
    if (n <= 6) return b[(int)(n - 1)];
    for (idx_t i = 7; i <= n; ++i) {
        seq_t pos = b[5] * 2 + b[4] + b[2] + b[1] * 2;
        seq_t neg = b[3] * 3 + b[0];
        seq_t x = pos - neg;
        b[0] = b[1]; b[1] = b[2]; b[2] = b[3]; b[3] = b[4]; b[4] = b[5]; b[5] = x;
    }
    return b[5];
}

seq_t a(idx_t n)
{
    seq_t v = A264507_a(n);
    return v * v;
}
