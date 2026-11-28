/*
 * A141133  a(n) = prime(prime(prime(A028815(n) - 1) - 1) - 1) - 1.
 * https://oeis.org/A141133
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = prime(prime(prime(prime(n)) - 1) - 1) - 1, a(0) = 1;
 *            prime(k) is found with an incrementally extended, segmented,
 *            odd-only bit sieve plus per-word prefix counts for fast
 *            selection
 * Range:     u8 n <= 4, u16 n <= 34, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

/* bit i of the sieve stands for the odd number 2i+1; set bit = composite */
static uint64_t *A141133_bits = NULL;
static uint32_t *A141133_cum = NULL;   /* odd primes in words before w */
static size_t A141133_nwords = 0;
static uint64_t A141133_total = 0;     /* odd primes in all sieved words */

static int A141133_popc(uint64_t x) { return __builtin_popcountll(x); }

static void A141133_extend(size_t new_nwords)
{
    size_t old = A141133_nwords;
    uint64_t *nb = (uint64_t *)realloc(A141133_bits, new_nwords * sizeof(uint64_t));
    if (!nb) exit(1);
    A141133_bits = nb;
    uint32_t *nc = (uint32_t *)realloc(A141133_cum, new_nwords * sizeof(uint32_t));
    if (!nc) exit(1);
    A141133_cum = nc;

    uint64_t hi_all = (uint64_t)new_nwords * 128;
    uint64_t r = 1;
    while (r * r <= hi_all) ++r;
    /* simple sieve for base primes up to r */
    char *comp = (char *)calloc((size_t)r + 1, 1);
    if (!comp) exit(1);
    uint32_t *bp = (uint32_t *)malloc(((size_t)r + 1) * sizeof(uint32_t));
    if (!bp) exit(1);
    size_t nbp = 0;
    for (uint64_t i = 3; i <= r; i += 2) {
        if (comp[i]) continue;
        bp[nbp++] = (uint32_t)i;
        for (uint64_t j = i * i; j <= r; j += 2 * i) comp[j] = 1;
    }
    free(comp);

    const size_t SEG = 4096;
    for (size_t w0 = old; w0 < new_nwords; w0 += SEG) {
        size_t w1 = w0 + SEG;
        if (w1 > new_nwords) w1 = new_nwords;
        memset(A141133_bits + w0, 0, (w1 - w0) * sizeof(uint64_t));
        uint64_t lo = (uint64_t)w0 * 128, hi = (uint64_t)w1 * 128;
        for (size_t t = 0; t < nbp; ++t) {
            uint64_t p = bp[t];
            if (p * p >= hi) break;
            uint64_t m = (lo + p - 1) / p * p;
            if ((m & 1) == 0) m += p;
            if (m < p * p) m = p * p;
            for (; m < hi; m += 2 * p) {
                uint64_t b = m >> 1;
                A141133_bits[b >> 6] |= (uint64_t)1 << (b & 63);
            }
        }
        if (w0 == 0) A141133_bits[0] |= 1;   /* 1 is not prime */
        for (size_t w = w0; w < w1; ++w) {
            A141133_cum[w] = (uint32_t)A141133_total;
            A141133_total += (uint64_t)A141133_popc(~A141133_bits[w]);
        }
    }
    free(bp);
    A141133_nwords = new_nwords;
}

static uint64_t A141133_prime(uint64_t k)
{
    if (k == 1) return 2;
    uint64_t r = k - 1;   /* r-th odd prime */
    while (A141133_total < r) {
        size_t nw = A141133_nwords ? A141133_nwords * 2 : 1024;
        A141133_extend(nw);
    }
    /* largest w with cum[w] < r */
    size_t lo = 0, hi = A141133_nwords - 1;
    while (lo < hi) {
        size_t mid = lo + (hi - lo + 1) / 2;
        if ((uint64_t)A141133_cum[mid] < r) lo = mid; else hi = mid - 1;
    }
    uint64_t j = r - A141133_cum[lo];
    uint64_t x = ~A141133_bits[lo];
    while (j > 1) { x &= x - 1; --j; }
    int bit = __builtin_ctzll(x);
    return (uint64_t)lo * 128 + 2 * (uint64_t)bit + 1;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    uint64_t x = A141133_prime((uint64_t)n);
    x = A141133_prime(x) - 1;
    x = A141133_prime(x) - 1;
    x = A141133_prime(x) - 1;
    return (seq_t)x;
}
