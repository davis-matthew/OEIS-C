/*
 * A271991  g_n(10) where g is the weak Goodstein function defined in A266202.
 * https://oeis.org/A271991
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, fini
 * Formula:   a(n) = g_n(10), g_0(10) = 10, g_k(10) = b_{k+1}(g_{k-1}(10)) -
 *            1, where b_{k+1} rewrites the base-(k+1) digits of the argument
 *            in base k+2 (weak Goodstein). The sequence is finite: it ends
 *            once the value reaches 0
 * Range:     u8 n <= 4, u16 n <= 40, u32 n <= 40, u64 n <= 40, u128 n <= 40,
 *            big any n
 * Validated: partial, pass, 41 terms through n = 40 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t val = 10;
    for (idx_t base = 2; base <= n + 1; ++base) {
        if (val == 0) break;
        seq_t tmp = val;
        seq_t new_val = 0;
        seq_t pw = 1;
        while (tmp > 0) {
            seq_t digit = tmp % (seq_t)base;
            new_val += digit * pw;
            pw *= (seq_t)(base + 1);
            tmp /= (seq_t)base;
        }
        val = new_val - 1;
    }
    return val;
}
