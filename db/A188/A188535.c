/*
 * A188535  Intersection of A188341 and A188532.
 * https://oeis.org/A188535
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th term, in increasing order, of the numbers common to
 *            A188341 and A188532 (base-6 candidates from A188532, tested for
 *            base-3 digits: none 0, at most one 1)
 * Range:     u8 n <= 7, u16 n <= 9, u32 n <= 9, u64 n <= 9, u128 n <= 9,
 *            big any n
 * Validated: partial, pass, 9 terms through n = 9 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A188532_a(idx_t n)
{
    idx_t L = 1;
    while (1) {
        idx_t count = (L + 4);
        if (n <= count)
            break;
        n -= count;
        ++L;
    }
    seq_t val = 0;
    if (n <= 4) {
        val = (seq_t)n;
        for (idx_t i = 1; i < L; ++i)
            val = val * (seq_t)6 + (seq_t)5;
    } else {
        val = (seq_t)5;
        idx_t rprime = n - 4;
        if (rprime <= L - 1) {
            idx_t excPos = 1 + rprime;
            for (idx_t i = 1; i < L; ++i) {
                if (i + 1 == excPos)
                    val = val * (seq_t)6 + (seq_t)4;
                else
                    val = val * (seq_t)6 + (seq_t)5;
            }
        } else {
            for (idx_t i = 1; i < L; ++i)
                val = val * (seq_t)6 + (seq_t)5;
        }
    }
    return val;
}

static int A188535_in_A188341(seq_t x)
{
    int ones = 0;
    if (x == 0) return 0;
    while (x > 0) {
        int d = (int)(long long)(x % 3);
        if (d == 0) return 0;
        if (d == 1) {
            ++ones;
            if (ones > 1) return 0;
        }
        x /= 3;
    }
    return 1;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t m;
    for (m = 1; m <= 3000000; ++m) {
        seq_t v = A188532_a(m);
        if (A188535_in_A188341(v)) {
            ++count;
            if (count == n) return v;
        }
    }
    return 0;
}
