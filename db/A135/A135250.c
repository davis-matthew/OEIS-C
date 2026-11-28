/*
 * A135250  a(n) = number of digits in the decimal expansion of A046967(n).
 * https://oeis.org/A135250
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, nonn
 * Formula:   a(n) = floor(k*log_10(2)) + 1 with k = A070826(n) =
 *            prod_{i=2..n} prime(i) (empty product 1), since A046967(n) =
 *            2^k; log_10(2) is a 54-digit constant
 * Range:     u8 none, u16 n <= 6, u32 n <= 10, u64 n <= 16, u128 n <= 20,
 *            big any n
 * Validated: partial, pass, 20 terms through n = 20 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

#define A135250_NL 6
#define A135250_MAXK 60

static bool A135250_isprime(uint64_t p)
{
    if (p < 2) return false;
    for (uint64_t d = 2; d * d <= p; ++d)
        if (p % d == 0) return false;
    return true;
}

seq_t a(idx_t n)
{
    /* log10(2) = 0.301029995 663981195 213738894 724493026 768189881 462108541 (little endian limbs) */
    static const uint64_t L[A135250_NL] = {
        462108541ULL, 768189881ULL, 724493026ULL,
        213738894ULL, 663981195ULL, 301029995ULL
    };
    const uint64_t B = 1000000000ULL;

    /* k = product of the odd primes up to the n-th prime */
    seq_t k = 1;
    uint64_t p = 2;
    for (idx_t i = 2; i <= n; ++i) {
        do { ++p; } while (!A135250_isprime(p));
        k *= (seq_t)p;
    }

    /* split k into base 1e9 limbs */
    uint64_t av[A135250_MAXK];
    int na = 0;
    while (k > 0 && na < A135250_MAXK) {
        av[na++] = (uint64_t)(long long)(k % (seq_t)B);
        k /= (seq_t)B;
    }

    /* product k * N, column-wise */
    uint64_t r[A135250_MAXK + A135250_NL + 2];
    int nr = na + A135250_NL + 1;
    uint64_t carry = 0;
    for (int c = 0; c < nr; ++c) {
        uint64_t s = carry;
        for (int j = 0; j < A135250_NL; ++j) {
            int i = c - j;
            if (i >= 0 && i < na)
                s += av[i] * L[j];
        }
        r[c] = s % B;
        carry = s / B;
    }

    /* integer part = limbs from index NL upward */
    seq_t val = 0;
    for (int c = nr - 1; c >= A135250_NL; --c)
        val = val * (seq_t)B + (seq_t)r[c];
    return val + 1;
}
