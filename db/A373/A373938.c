/*
 * A373938  Number of k in the range s(1), ..., s(n-1) such that gcd(k, s(n))
 *          > 1, where s = A089088.
 * https://oeis.org/A373938
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = #{ 0<=k<n : gcd(s(k), s(n)) > 1 }, s = A089088 (s(0)=1,
 *            s(1)=2, then composites in order with p inserted right after 2p
 *            for odd primes p); computed by generation and counting
 * Range:     u8 n <= 327, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static uint64_t *A373938_s = NULL;
static size_t A373938_len = 0, A373938_cap = 0;
static uint64_t A373938_cur = 4;

static bool A373938_isprime(uint64_t x)
{
    if (x < 2) return false;
    if (x % 2 == 0) return x == 2;
    for (uint64_t d = 3; d * d <= x; d += 2)
        if (x % d == 0) return false;
    return true;
}

static void A373938_push(uint64_t v)
{
    if (A373938_len == A373938_cap) {
        size_t nc = A373938_cap ? A373938_cap * 2 : 64;
        uint64_t *t = (uint64_t *)realloc(A373938_s, nc * sizeof(uint64_t));
        if (!t) exit(EXIT_FAILURE);
        A373938_s = t;
        A373938_cap = nc;
    }
    A373938_s[A373938_len++] = v;
}

static void A373938_gen(size_t n)
{
    if (A373938_len == 0) {
        A373938_push(1);
        A373938_push(2);
        A373938_cur = 4;
    }
    while (A373938_len <= n) {
        uint64_t c = A373938_cur;
        A373938_push(c);
        if ((c & 1) == 0) {
            uint64_t p = c >> 1;
            if (p > 2 && A373938_isprime(p)) A373938_push(p);
        }
        do { ++A373938_cur; } while (A373938_isprime(A373938_cur));
    }
}

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    A373938_gen(N);
    uint64_t v = A373938_s[N];
    uint64_t pr[20];
    int np = 0;
    uint64_t m = v;
    for (uint64_t d = 2; d * d <= m; d++) {
        if (m % d == 0) {
            pr[np++] = d;
            while (m % d == 0) m /= d;
        }
    }
    if (m > 1) pr[np++] = m;
    uint64_t cnt = 0;
    for (size_t i = 0; i < N; i++) {
        uint64_t x = A373938_s[i];
        for (int j = 0; j < np; j++) {
            if (x % pr[j] == 0) { cnt++; break; }
        }
    }
    return (seq_t)cnt;
}
