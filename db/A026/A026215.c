/*
 * A026215  a(n) is the position of n in A026214.
 * https://oeis.org/A026215
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of n in A026214, where A026214(m) = m/2 if m is
 *            even and its lowest nonzero ternary digit is 2, else ceil(3m/2);
 *            inverted by testing m = 2n, (2n-1)/3, 2n/3
 * Range:     u8 n <= 127, u16 n <= 10922, u32 n <= 10922, u64 n <= 10922,
 *            u128 n <= 10922, big any n
 * Validated: full, pass, 10922 terms through n = 10922 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>

static seq_t A026214_a(seq_t n)
{
    if ((n & 1) == 0) {
        seq_t m = n;
        while ((m % 3) == 0) m /= 3;
        if ((m % 3) == 2)
            return n / 2;
    }
    return (n * 3 + 1) / 2;
}

seq_t a(idx_t n)
{
    seq_t k = (seq_t)n;
    seq_t c = k * 2;
    if (A026214_a(c) == k) return c;
    seq_t t = k * 2 - 1;
    if (t % 3 == 0) {
        c = t / 3;
        if (c >= 1 && A026214_a(c) == k) return c;
    }
    t = k * 2;
    if (t % 3 == 0) {
        c = t / 3;
        if (c >= 1 && A026214_a(c) == k) return c;
    }
    return 0;
}
