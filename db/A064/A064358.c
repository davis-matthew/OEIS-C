/*
 * A064358  Inverse of sequence A052330 considered as a permutation of the
 *          natural numbers.
 * https://oeis.org/A064358
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, changed
 * Formula:   a(n) = A052331(n)+1, where A052331(n) = sum of 2^(i-1) over the
 *            Fermi-Dirac primes F_i = p^(2^k) in the Fermi-Dirac
 *            factorization of n, with F_1=2, F_2=3, F_3=4, F_4=5, ...
 *            (computed by trial division and counting)
 * Range:     u8 n <= 15, u16 n <= 40, u32 n <= 56, u64 n <= 56, u128 n <= 56,
 *            big any n
 * Validated: partial, pass, 56 terms through n = 56 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

/* is u a Fermi-Dirac prime: p^(2^k) with p prime */
static bool fd_is_fdprime(uint64_t u)
{
    if (u < 2) return false;
    uint64_t p = 2;
    while (p * p <= u && u % p != 0) p++;
    if (u % p != 0) return true;       /* u itself prime */
    uint64_t e = 0;
    while (u % p == 0) { u /= p; e++; }
    if (u != 1) return false;
    return (e & (e - 1)) == 0;
}

/* 1-based rank of v among Fermi-Dirac primes */
static uint64_t fd_rank(uint64_t v)
{
    uint64_t c = 0;
    for (uint64_t u = 2; u <= v; u++)
        if (fd_is_fdprime(u)) c++;
    return c;
}

seq_t a(idx_t n)
{
    seq_t result = 0;
    uint64_t t = (uint64_t)n;
    for (uint64_t p = 2; p * p <= t; p++) {
        if (t % p != 0) continue;
        uint64_t e = 0;
        while (t % p == 0) { t /= p; e++; }
        uint64_t v = p;
        while (e) {
            if (e & 1) {
                uint64_t r = fd_rank(v);
                seq_t b = 1;
                for (uint64_t k = 1; k < r; k++) b += b;
                result += b;
            }
            e >>= 1;
            if (e) v = v * v;
        }
    }
    if (t > 1) {
        uint64_t r = fd_rank(t);
        seq_t b = 1;
        for (uint64_t k = 1; k < r; k++) b += b;
        result += b;
    }
    return result + 1;
}
