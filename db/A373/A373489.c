/*
 * A373489  a(n) = 1 if A003415(n) is a multiple of A276085(n), otherwise 0,
 *          where A003415 is the arithmetic derivative and A276085 is the
 *          primorial base log-function.
 * https://oeis.org/A373489
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 1 if n==1 or A003415(n) mod A276085(n) == 0, else 0;
 *            A003415(n)=Sum_{p^e||n} e*n/p, A276085(n)=Sum_{p^e||n}
 *            e*(product of primes < p)
 * Range:     u8 n <= 38, u16 n <= 1011, u32 n <= 100000, u64 n <= 100000,
 *            u128 n <= 100000, big any n
 * Validated: full, pass, 100000 terms through n = 100000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool a373489_isprime(uint64_t k) {
    if (k < 2) return false;
    for (uint64_t d = 2; d * d <= k; d++)
        if (k % d == 0) return false;
    return true;
}

seq_t a(idx_t n) {
    if (n <= 1) return (seq_t)1;
    uint64_t rem = (uint64_t)n;
    seq_t N = (seq_t)n;
    seq_t D = 0, L = 0;
    seq_t pp = 1; /* product of primes < p */
    uint64_t p = 2;
    for (; p * p <= rem; p++) {
        if (!a373489_isprime(p)) continue;
        if (rem % p == 0) {
            unsigned e = 0;
            while (rem % p == 0) { rem /= p; e++; }
            D += (N / (seq_t)p) * (seq_t)e;
            L += (seq_t)e * pp;
        }
        pp = pp * (seq_t)p;
    }
    if (rem > 1) {
        for (; p < rem; p++)
            if (a373489_isprime(p)) pp = pp * (seq_t)p;
        D += N / (seq_t)rem;
        L += pp;
    }
    if (L == 0) return (seq_t)0;
    return (D % L == 0) ? (seq_t)1 : (seq_t)0;
}
