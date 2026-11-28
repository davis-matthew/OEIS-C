/*
 * A173257  Pell sequence entry points for primes == 1 (mod 4).
 * https://oeis.org/A173257
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = A214028(A002144(n)); A002144(n) = n-th prime == 1 (mod 4)
 *            found by search, A214028(p) = least k with p | Pell(k),
 *            Pell(0)=0, Pell(1)=1, Pell(k)=2*Pell(k-1)+Pell(k-2)
 * Range:     u8 n <= 46, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool pell_isprime(uint64_t p) {
    if (p < 2) return false;
    if (p % 2 == 0) return p == 2;
    for (uint64_t i = 3; i * i <= p; i += 2)
        if (p % i == 0) return false;
    return true;
}

seq_t a(idx_t n)
{
    uint64_t count = 0, p = 1;
    while (count < (uint64_t)n) {
        p += 4;
        if (pell_isprime(p)) count++;
    }
    uint64_t prev = 0, cur = 1;
    uint64_t k = 1;
    while (cur != 0) {
        uint64_t nx = (2 * cur + prev) % p;
        prev = cur;
        cur = nx;
        k++;
    }
    return (seq_t)k;
}
