/*
 * A351450  a(n) = A064989(A048250(A003961(n))).
 * https://oeis.org/A351450
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, mult
 * Formula:   a(n) = A064989(A048250(A003961(n))); computed as the product
 *            over distinct primes p | n of A064989(nextprime(p)+1), where
 *            A064989 is completely multiplicative with a(2)=1 and a(odd prime
 *            r)=prevprime(r)
 * Range:     u8 n <= 522, u16 n <= 20000, u32 n <= 20000, u64 n <= 20000,
 *            u128 n <= 20000, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A351450_isp(uint64_t x)
{
    if (x < 2) return false;
    if (x % 2 == 0) return x == 2;
    for (uint64_t d = 3; d <= x / d; d += 2)
        if (x % d == 0) return false;
    return true;
}

static uint64_t A351450_nextp(uint64_t p)
{
    uint64_t q = p + 1;
    while (!A351450_isp(q)) ++q;
    return q;
}

static uint64_t A351450_prevp(uint64_t p)
{
    uint64_t q = p - 1;
    while (!A351450_isp(q)) --q;
    return q;
}

/* A064989 of a small number m */
static seq_t A351450_A064989(uint64_t m)
{
    seq_t res = 1;
    while (m % 2 == 0) m /= 2;
    for (uint64_t r = 3; r <= m / r; r += 2) {
        if (m % r == 0) {
            seq_t b = (seq_t)A351450_prevp(r);
            while (m % r == 0) {
                m /= r;
                res *= b;
            }
        }
    }
    if (m > 1) res *= (seq_t)A351450_prevp(m);
    return res;
}

seq_t a(idx_t n)
{
    seq_t result = 1;
    uint64_t m = (uint64_t)n;
    if (m < 1) return 0;
    for (uint64_t p = 2; p <= m / p; ++p) {
        if (m % p == 0) {
            while (m % p == 0) m /= p;
            result *= A351450_A064989(A351450_nextp(p) + 1);
        }
    }
    if (m > 1)
        result *= A351450_A064989(A351450_nextp(m) + 1);
    return result;
}
