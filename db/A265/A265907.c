/*
 * A265907  a(1) = 1; for n > 1, a(n) = a(n-1) + A255411(a(n-1)).
 * https://oeis.org/A265907
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(1) = 1; a(n) = a(n-1) + A255411(a(n-1)) for n > 1
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 10, u64 n <= 17, u128 n <= 30,
 *            big any n
 * Validated: full, pass, 120 terms through n = 120 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A255411_a(seq_t n)
{
    unsigned char dig[160];
    unsigned int k = 0;
    seq_t rem = n;
    while (rem > 0) {
        unsigned int d = k + 2;
        dig[k] = (unsigned char)(long long)(rem % (seq_t)d);
        rem /= (seq_t)d;
        ++k;
    }
    seq_t result = 0;
    seq_t fact = 1;
    for (unsigned int i = 1; i <= k + 1; ++i) {
        if (i > 1 && dig[i - 2] != 0) {
            result += (seq_t)((unsigned)dig[i - 2] + 1u) * fact;
        }
        fact *= (seq_t)(i + 1);
    }
    return result;
}

seq_t a(idx_t n)
{
    seq_t v = 1;
    for (idx_t i = 1; i < n; ++i) {
        v = v + A255411_a(v);
    }
    return v;
}
