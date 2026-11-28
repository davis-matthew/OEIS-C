/*
 * A026604  a(n) = s(1) + s(2) + ... + s(n), where s = A026600.
 * https://oeis.org/A026604
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n + Sum_{m=0..n-1} (A053735(m) mod 3), where A053735 is
 *            the base-3 digit sum; computed by a digit-wise count over base-3
 *            digits of n
 * Range:     u8 n <= 59, u16 n <= 59, u32 n <= 59, u64 n <= 59, u128 n <= 59,
 *            big any n
 * Validated: partial, pass, 59 terms through n = 59 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    int dig[48];
    int len = 0;
    idx_t t = n;
    while (t != 0) {
        dig[len++] = (int)(t % 3);
        t /= 3;
    }
    seq_t total = (seq_t)n;
    seq_t pw = 1;
    for (int i = 1; i < len; i++) pw = pw * 3;   /* 3^(len-1) */
    int p = 0;
    for (int k = len - 1; k >= 0; k--) {
        int d = dig[k];
        if (k >= 1) {
            total += (seq_t)d * pw;
            pw = pw / 3;
        } else {
            for (int j = 0; j < d; j++) total += (seq_t)((p + j) % 3);
        }
        p = (p + d) % 3;
    }
    return total;
}
