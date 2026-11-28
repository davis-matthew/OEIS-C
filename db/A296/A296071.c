/*
 * A296071  a(n) = Product_{d|n, d<n} A019565(A289813(A295882(d))); a product
 *          obtained from the 1's present in balanced ternary representation
 *          of the deficiencies of the proper divisors of n.
 * https://oeis.org/A296071
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Product_{d|n, d<n} A019565(A289813(A295882(d))); for each
 *            proper divisor d, write 2d-sigma(d) in balanced ternary and
 *            multiply prime(k+1) over the positions k holding a digit 1
 * Range:     u8 n <= 29, u16 n <= 69, u32 n <= 299, u64 n <= 839,
 *            u128 n <= 2519, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static const uint32_t A296071_primes[64] = {
    2, 3, 5, 7, 11, 13, 17, 19,
    23, 29, 31, 37, 41, 43, 47, 53,
    59, 61, 67, 71, 73, 79, 83, 89,
    97, 101, 103, 107, 109, 113, 127, 131,
    137, 139, 149, 151, 157, 163, 167, 173,
    179, 181, 191, 193, 197, 199, 211, 223,
    227, 229, 233, 239, 241, 251, 257, 263,
    269, 271, 277, 281, 283, 293, 307, 311
};

static long long A296071_sigma(uint64_t n)
{
    long long s = 0;
    for (uint64_t i = 1; i <= n / i; ++i) {
        if (n % i == 0) {
            uint64_t j = n / i;
            s += (long long)i;
            if (i != j) s += (long long)j;
        }
    }
    return s;
}

static seq_t A296071_term(uint64_t d)
{
    long long m = 2 * (long long)d - A296071_sigma(d);
    seq_t res = 1;
    int pos = 0;
    while (m != 0 && pos < 64) {
        int r = (int)(((m % 3) + 3) % 3);
        if (r == 0) {
            m /= 3;
        } else if (r == 1) {
            res *= (seq_t)A296071_primes[pos];
            m = (m - 1) / 3;
        } else {
            m = (m + 1) / 3;
        }
        ++pos;
    }
    return res;
}

seq_t a(idx_t n)
{
    seq_t result = 1;
    uint64_t N = (uint64_t)n;
    for (uint64_t i = 1; i <= N / i; ++i) {
        if (N % i == 0) {
            uint64_t j = N / i;
            if (i < N) result *= A296071_term(i);
            if (j != i && j < N) result *= A296071_term(j);
        }
    }
    return result;
}
