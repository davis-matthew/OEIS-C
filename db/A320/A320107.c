/*
 * A320107  a(n) = A001227(A252463(n)).
 * https://oeis.org/A320107
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A001227(A252463(n)); A252463(1)=1, A252463(2m)=m,
 *            A252463(odd n)=A064989(n) (each odd prime p^e ->
 *            prevprime(p)^e). a(1)=1
 * Range:     u8 n <= 16384, u16 n <= 16384, u32 n <= 16384, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A320107_isp(uint64_t x)
{
    if (x < 2) return false;
    if (x % 2 == 0) return x == 2;
    for (uint64_t d = 3; d * d <= x; d += 2)
        if (x % d == 0) return false;
    return true;
}

static uint64_t A320107_prevprime(uint64_t p)
{
    uint64_t q = p - 1;
    while (q >= 2 && !A320107_isp(q)) --q;
    return q;
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    seq_t result = 1;
    if (m <= 1) return result;

    if ((m & 1u) == 0) {
        /* A252463(n) = n/2; count its odd divisors */
        m >>= 1;
        while (m % 2 == 0) m /= 2;
        for (uint64_t d = 3; d * d <= m; d += 2) {
            if (m % d == 0) {
                uint64_t e = 0;
                while (m % d == 0) { m /= d; ++e; }
                result *= (seq_t)(e + 1);
            }
        }
        if (m > 1) result *= 2;
        return result;
    }

    /* odd n: A064989(n) = prod prevprime(p)^e; the primes prevprime(p) are
       distinct, so the odd-divisor count is prod (e+1) over p with prevprime(p) > 2 */
    for (uint64_t p = 3; p * p <= m; p += 2) {
        if (m % p == 0) {
            uint64_t e = 0;
            while (m % p == 0) { m /= p; ++e; }
            if (A320107_prevprime(p) > 2) result *= (seq_t)(e + 1);
        }
    }
    if (m > 1) {
        if (A320107_prevprime(m) > 2) result *= 2;
    }
    return result;
}
