/*
 * A332224  a(n) = A087808(sigma(n)).
 * https://oeis.org/A332224
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A087808(sigma(n)); A087808: a(0)=0, a(2n)=2*a(n),
 *            a(2n+1)=a(n)+1
 * Range:     u8 n <= 107, u16 n <= 16383, u32 n <= 16383, u64 n <= 16383,
 *            u128 n <= 16383, big any n
 * Validated: full, pass, 16383 terms through n = 16383 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A087808_a(seq_t m)
{
    if (m == 0)
        return (seq_t)0;
    if ((m & 1) == 0)
        return (seq_t)2 * A087808_a(m >> 1);
    return A087808_a(m >> 1) + (seq_t)1;
}

static seq_t A000203_a(idx_t n)
{
    seq_t result = 1;
    uint64_t m = (uint64_t)n;
    uint64_t p;

    for (p = 2; p * p <= m; p += (p == 2 ? 1 : 2)) {
        if (m % p == 0) {
            seq_t term = 1;
            seq_t pw = 1;
            while (m % p == 0) {
                m /= p;
                pw *= (seq_t)p;
                term += pw;
            }
            result *= term;
        }
    }
    if (m > 1) {
        result *= ((seq_t)m + 1);
    }
    return result;
}

seq_t a(idx_t n)
{
    return A087808_a(A000203_a(n));
}
