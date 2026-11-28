/*
 * A379213  a(n) is the number of nonnegative integers m such that A184615(m)
 *          = A003714(n).
 * https://oeis.org/A379213
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = Product_{k = 1..A005811(A003714(n))}
 *            A000045(A101211(A003714(n), k) + [k = A005811(A003714(n))]),
 *            where the runs r_1..r_w of the binary expansion of A003714(n)
 *            are read from the most significant bit, so r_w is the run of
 *            lowest bits; a(0) = 1 (empty product)
 * Range:     u8 n <= 609, u16 n <= 10946, u32 n <= 10946, u64 n <= 10946,
 *            u128 n <= 10946, big any n
 * Validated: full, pass, 10947 terms through n = 10946 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A379213_fib(unsigned n)
{
    seq_t x = 0, y = 1;
    unsigned i;
    for (i = 0; i < n; i++) {
        seq_t t = x + y;
        x = y;
        y = t;
    }
    return x;
}

static uint64_t A379213_fibbinary(uint64_t n)
{
    uint64_t f[92];
    int k, i;
    uint64_t rem = n;
    uint64_t result = 0;

    f[0] = 1;
    f[1] = 2;
    k = 2;
    while (k < 92 && f[k - 1] <= rem) {
        f[k] = f[k - 1] + f[k - 2];
        k++;
    }
    for (i = k - 1; i >= 0; i--) {
        result = result * 2;
        if (f[i] <= rem) {
            rem -= f[i];
            result = result + 1;
        }
    }
    return result;
}

seq_t a(idx_t n)
{
    uint64_t m = A379213_fibbinary((uint64_t)n);
    seq_t prod = 1;
    int first = 1;

    /* Runs are scanned from the least significant bit; the first run found
       is r_w (the last run in MSB-first order) and gets the +1. */
    while (m != 0) {
        unsigned bit = (unsigned)(m & 1u);
        unsigned len = 0;
        while (m != 0 && (unsigned)(m & 1u) == bit) {
            len++;
            m >>= 1;
        }
        if (first) {
            len++;
            first = 0;
        }
        prod = prod * A379213_fib(len);
    }
    return prod;
}
