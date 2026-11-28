/*
 * A351082  a(n) = Product_{d|n} A019565(A289814(d)); a product obtained from
 *          the 2-digits present in ternary expansions of the divisors of n.
 * https://oeis.org/A351082
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = Product_{d|n} A019565(A289814(d)), where
 *            A019565(A289814(d)) = Product of prime(k+1) over ternary digit
 *            positions k (0-based) of d that hold a 2
 * Range:     u8 n <= 23, u16 n <= 71, u32 n <= 78, u64 n <= 78, u128 n <= 78,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 78 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static const uint32_t A351082_primes[64] = {
    2, 3, 5, 7, 11, 13, 17, 19,
    23, 29, 31, 37, 41, 43, 47, 53,
    59, 61, 67, 71, 73, 79, 83, 89,
    97, 101, 103, 107, 109, 113, 127, 131,
    137, 139, 149, 151, 157, 163, 167, 173,
    179, 181, 191, 193, 197, 199, 211, 223,
    227, 229, 233, 239, 241, 251, 257, 263,
    269, 271, 277, 281, 283, 293, 307, 311
};

static seq_t A351082_term(idx_t d)
{
    seq_t r = 1;
    int pos = 0;
    while (d > 0) {
        if (d % 3 == 2) r *= (seq_t)A351082_primes[pos];
        d /= 3;
        pos++;
    }
    return r;
}

seq_t a(idx_t n)
{
    seq_t res = 1;
    for (idx_t i = 1; i * i <= n; i++) {
        if (n % i != 0) continue;
        idx_t j = n / i;
        res *= A351082_term(i);
        if (j != i) res *= A351082_term(j);
    }
    return res;
}
