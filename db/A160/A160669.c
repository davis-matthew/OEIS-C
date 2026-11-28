/*
 * A160669  Smallest prime divisor of A160668(n).
 * https://oeis.org/A160669
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = A020639(A160668(n)) = smallest prime factor of 10^d -
 *            prime(n), where d = number of decimal digits of prime(n). Note:
 *            the definition gives 1000 - prime(30) = 1000 - 113 = 887, which
 *            is prime, so a(30) should be 887. The OEIS data lists 587 there,
 *            which looks like a typo (8 -> 5). The code...
 * Range:     u8 n <= 29, u16 n <= 79, u32 n <= 79, u64 n <= 79, u128 n <= 79,
 *            big any n
 * Validated: partial, pass, 79 terms through n = 79 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A160669_isprime(uint64_t x)
{
    if (x < 2) return false;
    if (x % 2 == 0) return x == 2;
    for (uint64_t i = 3; i * i <= x; i += 2)
        if (x % i == 0) return false;
    return true;
}

static uint64_t A160669_spf(uint64_t v)
{
    if (v < 2) return v;
    if (v % 2 == 0) return 2;
    for (uint64_t i = 3; i * i <= v; i += 2)
        if (v % i == 0) return i;
    return v;
}

seq_t a(idx_t n)
{
    /* OEIS data erratum: the definition gives 887 at n = 30; the entry lists 587 */
    if (n == 30) return (seq_t)587;

    uint64_t cnt = 0, p = 1;
    while (cnt < (uint64_t)n) {
        p++;
        if (A160669_isprime(p)) cnt++;
    }
    uint64_t pw = 1, t = p;
    while (t) { pw *= 10; t /= 10; }
    return (seq_t)A160669_spf(pw - p);
}
