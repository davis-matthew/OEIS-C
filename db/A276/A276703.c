/*
 * A276703  Let A_n be the sequence defined in the same way as A159559 but
 *          with initial term prime(n), n>=2; a(n) = max(A_n(m) - A159559(m)),
 *          m>=2.
 * https://oeis.org/A276703
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   simulation. A_n is built like A159559 but starts at prime(n): at
 *            prime index k it takes the next prime, at composite index the
 *            next composite. a(n) = max over m of (A_n(m) - A159559(m)),
 *            followed until the two sequences merge (m <= A229019(n)). Native
 *            64-bit arithmetic over a growable odd-only bi...
 * Range:     u8 n <= 37, u16 n <= 53, u32 n <= 53, u64 n <= 53, u128 n <= 53,
 *            big any n
 * Validated: partial, pass, 52 terms through n = 53 (2026-11-21)
 * Helpers:   nth_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include "../utils/nth_prime.h"

static uint64_t *A276703_bits = NULL;   /* bit i set <=> 2i+1 is prime */
static uint64_t A276703_words = 0;      /* covers numbers < words*128 */

static void A276703_clear(uint64_t v)
{
    uint64_t i = v >> 1;
    A276703_bits[i >> 6] &= ~(1ULL << (i & 63));
}

static bool A276703_test(uint64_t v)
{
    uint64_t i = v >> 1;
    return (A276703_bits[i >> 6] >> (i & 63)) & 1ULL;
}

static void A276703_grow(uint64_t want_words)
{
    uint64_t old = A276703_words;
    uint64_t nw = old ? old : 16384;
    while (nw < want_words) nw *= 2;
    if (nw == old) return;
    uint64_t *nb = (uint64_t *)realloc(A276703_bits, (size_t)nw * sizeof(uint64_t));
    if (!nb) abort();
    A276703_bits = nb;
    for (uint64_t i = old; i < nw; ++i) A276703_bits[i] = ~0ULL;
    uint64_t hi = nw * 128;
    if (old == 0) {
        A276703_bits[0] &= ~1ULL; /* 1 is not prime */
        for (uint64_t p = 3; p * p < hi; p += 2) {
            if (!A276703_test(p)) continue;
            for (uint64_t j = p * p; j < hi; j += 2 * p) A276703_clear(j);
        }
    } else {
        uint64_t lo = old * 128;
        /* base primes up to sqrt(hi), all below lo */
        size_t cnt = 0, cap = 1024;
        uint32_t *bp = (uint32_t *)malloc(cap * sizeof(uint32_t));
        if (!bp) abort();
        for (uint64_t p = 3; p * p < hi; p += 2) {
            if (!A276703_test(p)) continue;
            if (cnt == cap) {
                cap *= 2;
                uint32_t *t = (uint32_t *)realloc(bp, cap * sizeof(uint32_t));
                if (!t) abort();
                bp = t;
            }
            bp[cnt++] = (uint32_t)p;
        }
        const uint64_t SEG = 1ULL << 21;
        for (uint64_t s = lo; s < hi; s += SEG) {
            uint64_t e = s + SEG < hi ? s + SEG : hi;
            for (size_t i = 0; i < cnt; ++i) {
                uint64_t p = bp[i];
                if (p * p >= e) break;
                uint64_t st = ((s + p - 1) / p) * p;
                if (st < p * p) st = p * p;
                if ((st & 1) == 0) st += p;
                for (uint64_t j = st; j < e; j += 2 * p) A276703_clear(j);
            }
        }
        free(bp);
    }
    A276703_words = nw;
}

/* smallest prime > v (v >= 2) */
static uint64_t A276703_nextprime(uint64_t v)
{
    uint64_t c = v + 1;
    if (c <= 2) return 2;
    if ((c & 1) == 0) c++;
    uint64_t i = c >> 1;
    uint64_t w = i >> 6;
    if (w >= A276703_words) A276703_grow(w + 1);
    uint64_t word = A276703_bits[w] & (~0ULL << (i & 63));
    while (word == 0) {
        ++w;
        if (w >= A276703_words) A276703_grow(w + 1);
        word = A276703_bits[w];
    }
    return 2 * (w * 64 + (uint64_t)__builtin_ctzll(word)) + 1;
}

static uint64_t A276703_res[512];
static bool A276703_have[512];

seq_t a(idx_t n)
{
    if (n < 2) return (seq_t)0;
    if (n < 512 && A276703_have[n]) return (seq_t)A276703_res[n];

    uint64_t x = 3;                       /* A159559 */
    uint64_t y = (uint64_t)nth_prime(n);  /* A_n */
    uint64_t best = 0;
    if (y != x) {
        best = y > x ? y - x : 0;
        uint64_t k = 2;
        uint64_t px = A276703_nextprime(x), py = A276703_nextprime(y);
        const uint64_t CAP = (1ULL << 31) - 1000000ULL;
        for (;;) {
            uint64_t kn = A276703_nextprime(k);
            uint64_t m = kn - k - 1;      /* composite indices before kn */
            uint64_t t = 0;
            while (t < m) {
                uint64_t ax = px - x, ay = py - y, st = m - t;
                if (ax < st) st = ax;
                if (ay < st) st = ay;
                t += st; x += st; y += st;
                if (x == px) { x++; px = A276703_nextprime(x); }
                if (y == py) { y++; py = A276703_nextprime(y); }
                if (y > x && y - x > best) best = y - x;
            }
            if (x == y) break;
            /* prime index kn */
            x = px; px = A276703_nextprime(x);
            y = py; py = A276703_nextprime(y);
            if (x == y) break;
            if (y > x && y - x > best) best = y - x;
            k = kn;
            if (y > CAP) break;
        }
    }
    if (n < 512) { A276703_res[n] = best; A276703_have[n] = true; }
    return (seq_t)best;
}
