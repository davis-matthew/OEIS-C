/*
 * A077040  Primes p such that abs(A077039(A049084(p))) <= p.
 * https://oeis.org/A077040
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th prime p with |A077039(pi(p))| <= p, where A077039(k)
 *            = sum_{j=2..k} (+prime(j) if prime(j)==1 mod 4, else -prime(j));
 *            found by a sieve with a running sum
 * Range:     u8 n <= 30, u16 n <= 598, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    uint64_t limit = 4096;
    for (;;) {
        unsigned char *comp = (unsigned char *)calloc((size_t)limit + 1, 1);
        if (!comp) return (seq_t)0;
        for (uint64_t i = 2; i * i <= limit; ++i) {
            if (comp[i]) continue;
            for (uint64_t m = i * i; m <= limit; m += i) comp[m] = 1;
        }
        long long sum = 0;
        idx_t count = 0;
        for (uint64_t p = 2; p <= limit; ++p) {
            if (comp[p]) continue;
            if (p != 2) {
                if ((p & 3) == 1) sum += (long long)p;
                else sum -= (long long)p;
            }
            long long ab = sum < 0 ? -sum : sum;
            if ((uint64_t)ab <= p) {
                if (++count == n) {
                    free(comp);
                    return (seq_t)p;
                }
            }
        }
        free(comp);
        limit *= 4;
    }
}
