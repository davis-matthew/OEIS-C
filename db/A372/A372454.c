/*
 * A372454  a(n) = A372444(n) - A086893(1+A372449(n)).
 * https://oeis.org/A372454
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A372444(n) - A086893(1+A000523(A372444(n))), where
 *            A372444(0) = 27, A372444(n) = A371094(A372444(n-1));
 *            A086893(1)=1, A086893(2)=3, A086893(k+2)=4*A086893(k)+1
 * Range:     i8 n <= 0, i16 n <= 2, i32 n <= 3, i64 n <= 4, i128 n <= 5,
 *            big any n
 * Validated: full, pass, 11 terms through n = 10 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A372444_step(seq_t k)
{
    seq_t m = 3 * k + 1;
    int e = 0;
    seq_t t = m;
    if (t == 0) return 0;
    while ((t & 1) == 0) {
        e++;
        t >>= 1;
    }
    seq_t pow2e = ((seq_t)1) << e;
    seq_t pow4e = pow2e * pow2e;
    return m * pow2e + (pow4e - 1) / 3;
}

static seq_t A372454_A086893(idx_t n)
{
    if (n == 0) return (seq_t)0;
    seq_t val;
    idx_t i;
    if ((n & 1) != 0) {
        val = (seq_t)1;
        i = 3;
    } else {
        val = (seq_t)3;
        i = 4;
    }
    for (; i <= n; i += 2)
        val = (seq_t)4 * val + (seq_t)1;
    return val;
}

seq_t a(idx_t n)
{
    seq_t x = 27;
    for (idx_t i = 0; i < n; i++) {
        x = A372444_step(x);
    }
    /* bit length of x = 1 + floor(log2 x) */
    idx_t len = 0;
    seq_t t = x;
    while (t > 0) {
        t >>= 1;
        len++;
    }
    return x - A372454_A086893(len);
}
