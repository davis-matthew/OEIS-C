/*
 * A168158  Indices n for which A168157(n) is prime.
 * https://oeis.org/A168158
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search: a(n) = n-th index m such that A168157(m) = m*A035100(m)
 *            - A095375(m) is prime, where the matrix rows are the first m
 *            primes padded to the bit length of prime(m)
 * Range:     u8 n <= 42, u16 n <= 57, u32 n <= 57, u64 n <= 57, u128 n <= 57,
 *            big any n
 * Validated: partial, pass, 57 terms through n = 57 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static int A168158_isp(uint64_t x)
{
    if (x < 2) return 0;
    if (x < 4) return 1;
    if ((x & 1ULL) == 0) return 0;
    for (uint64_t d = 3; d * d <= x; d += 2)
        if (x % d == 0) return 0;
    return 1;
}

static uint64_t *A168158_primes = NULL;
static uint64_t A168158_pcnt = 0, A168158_pcap = 0;
static uint64_t A168158_ones = 0;       /* sum of popcounts of primes consumed */

static uint64_t *A168158_found = NULL;
static uint64_t A168158_cnt = 0, A168158_cap = 0;

static uint64_t A168158_next_prime(void)
{
    uint64_t c = A168158_pcnt ? A168158_primes[A168158_pcnt - 1] + 1 : 2;
    for (;;) {
        int ok = 1;
        if (c > 2 && (c & 1ULL) == 0) { c++; continue; }
        for (uint64_t i = 0; i < A168158_pcnt; i++) {
            uint64_t p = A168158_primes[i];
            if (p * p > c) break;
            if (c % p == 0) { ok = 0; break; }
        }
        if (ok) break;
        c++;
    }
    if (A168158_pcnt == A168158_pcap) {
        A168158_pcap = A168158_pcap ? A168158_pcap * 2 : 1024;
        A168158_primes = (uint64_t *)realloc(A168158_primes, A168158_pcap * sizeof(uint64_t));
        if (!A168158_primes) abort();
    }
    A168158_primes[A168158_pcnt++] = c;
    return c;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    while (A168158_cnt < (uint64_t)n) {
        uint64_t p = A168158_next_prime();
        uint64_t m = A168158_pcnt;
        A168158_ones += (uint64_t)__builtin_popcountll(p);
        unsigned len = 0;
        uint64_t v = p;
        while (v) { len++; v >>= 1; }
        uint64_t zeros = m * (uint64_t)len - A168158_ones;
        if (A168158_isp(zeros)) {
            if (A168158_cnt == A168158_cap) {
                A168158_cap = A168158_cap ? A168158_cap * 2 : 64;
                A168158_found = (uint64_t *)realloc(A168158_found, A168158_cap * sizeof(uint64_t));
                if (!A168158_found) abort();
            }
            A168158_found[A168158_cnt++] = m;
        }
    }
    return (seq_t)A168158_found[n - 1];
}
