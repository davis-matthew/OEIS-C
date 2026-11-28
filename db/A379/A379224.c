/*
 * A379224  The reversing binary representation of the sum of the divisors of
 *          the n-th odd square: a(n) = A065621(A379223(n)).
 * https://oeis.org/A379224
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A065621(sigma((2n-1)^2)), A065621(m) = m XOR ((m -
 *            lowbit(m)) << 1)
 * Range:     u8 n <= 5, u16 n <= 67, u32 n <= 15592, u64 n <= 20000,
 *            u128 n <= 20000, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

static seq_t A379223_a(idx_t n)
{
    idx_t t = 2 * n - 1;
    seq_t result = (seq_t)1;

    for (idx_t i = 3; i <= t / i; i += 2) {
        if (t % i == 0) {
            idx_t e = 0;
            while (t % i == 0) {
                ++e;
                t /= i;
            }
            seq_t p = (seq_t)i;
            /* sigma(p^(2e)) = 1 + p + ... + p^(2e) */
            seq_t term = (seq_t)1;
            seq_t pw = (seq_t)1;
            for (idx_t k = 0; k < 2 * e; ++k) {
                pw *= p;
                term += pw;
            }
            result *= term;
        }
    }

    if (t > 1) {
        seq_t p = (seq_t)t;
        result *= ((seq_t)1 + p + p * p);
    }
    return result;
}

static seq_t A065621_a(seq_t m)
{
    seq_t low = m & ((seq_t)0 - m);
    return m ^ ((m - low) << 1);
}

seq_t a(idx_t n)
{
    return A065621_a(A379223_a(n));
}
