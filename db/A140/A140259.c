/*
 * A140259  a(0)=3; a(n)=A002264(n+11) if a(n-1)=1, a(n) = a(n-1)-1 if (n-1)
 *          mod 3 <> 0, otherwise a(n-1).
 * https://oeis.org/A140259
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0)=3; a(n) = floor((n+11)/3) if a(n-1)=1, else a(n-1)-1 if
 *            (n-1) mod 3 <> 0, else a(n-1)
 * Range:     u8 n <= 86, u16 n <= 86, u32 n <= 86, u64 n <= 86, u128 n <= 86,
 *            big any n
 * Validated: partial, pass, 87 terms through n = 86 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A002264_a(idx_t n)
{
    return (seq_t)(n / 3);
}

seq_t a(idx_t n)
{
    seq_t v = 3;
    idx_t i;
    for (i = 1; i <= n; i++) {
        if (v == 1) {
            v = A002264_a(i + 11);
        } else if ((i - 1) % 3 != 0) {
            v = v - 1;
        }
    }
    return v;
}
