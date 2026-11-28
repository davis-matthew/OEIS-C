/*
 * A334199  a(n) is the first occurrence of n in A334200.
 * https://oeis.org/A334199
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = least k with A334200(k) = n, a(0) = 1; found by a linear
 *            sieve that computes A334200 over a range that doubles in size
 *            until n first appears. A334200 is fully additive: f(1)=0,
 *            f(2)=1, f(3)=2, f(p) = 1 + f((nextprime(p)+1)/2) for primes p >
 *            3
 * Range:     u8 n <= 11, u16 n <= 23, u32 n <= 33, u64 n <= 33, u128 n <= 33,
 *            big any n
 * Validated: partial, pass, 34 terms through n = 33 (2026-11-21)
 * Helpers:   next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/next_prime.h"

static uint64_t A334199_first[256];
static uint64_t A334199_doneL = 0;

static bool A334199_sieve(uint64_t L)
{
    unsigned char *f = (unsigned char *)calloc((size_t)L + 1, 1);
    if (!f)
        return false;
    size_t pcap = 1024, pcnt = 0;
    uint32_t *pr = (uint32_t *)malloc(pcap * sizeof(uint32_t));
    if (!pr) {
        free(f);
        return false;
    }
    /* pass 1: mark composites with a sentinel so unvisited primes stay 0 */
    for (uint64_t i = 2; i * i <= L; ++i)
        if (f[i] == 0)
            for (uint64_t j = i * i; j <= L; j += i)
                f[j] = 255;
    /* pass 2: linear sieve computing f */
    for (uint64_t i = 2; i <= L; ++i) {
        if (f[i] == 0) {
            if (i <= 3) {
                f[i] = (unsigned char)(i - 1);
            } else {
                uint64_t j = i + 1;
                while (j <= L && f[j] != 0)
                    ++j;
                uint64_t q = (j <= L) ? j : next_prime(i);
                f[i] = (unsigned char)(1 + f[(q + 1) / 2]);
            }
            if (pcnt == pcap) {
                pcap *= 2;
                uint32_t *np = (uint32_t *)realloc(pr, pcap * sizeof(uint32_t));
                if (!np) {
                    free(pr);
                    free(f);
                    return false;
                }
                pr = np;
            }
            pr[pcnt++] = (uint32_t)i;
        }
        for (size_t t = 0; t < pcnt; ++t) {
            uint64_t p = pr[t];
            uint64_t m = p * i;
            if (m > L)
                break;
            f[m] = (unsigned char)(f[p] + f[i]);
            if (i % p == 0)
                break;
        }
        if (A334199_first[f[i]] == 0)
            A334199_first[f[i]] = i;
    }
    free(pr);
    free(f);
    A334199_doneL = L;
    return true;
}

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)1;
    if ((uint64_t)n >= 200)
        return (seq_t)0;
    if (A334199_first[n] != 0)
        return (seq_t)A334199_first[n];
    uint64_t L = A334199_doneL ? A334199_doneL * 2 : 1024;
    while (L <= ((uint64_t)1 << 30)) {
        if (!A334199_sieve(L))
            return (seq_t)0;
        if (A334199_first[n] != 0)
            return (seq_t)A334199_first[n];
        L *= 2;
    }
    return (seq_t)0;
}
