/*
 * A394575  Anti-admirable numbers. A number k is anti-admirable if there
 *          exists an anti-divisor d of k such that A066417(k) - 2d = 2k.
 * https://oeis.org/A394575
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy, changed
 * Formula:   a(n) = n-th k such that A066417(k) - 2*d = 2*k for some
 *            anti-divisor d of k, where A066417(k) = sigma(2k-1) +
 *            sigma(2k+1) + sigma(k/2^v)*2^(v+1) - 6k - 2, v = v2(k). Found by
 *            a search over k, with sigma computed by a segmented sieve and
 *            the terms cached
 * Range:     u8 n <= 3, u16 n <= 90, u32 n <= 150, u64 n <= 150,
 *            u128 n <= 150, big any n
 * Validated: full, pass, 150 terms through n = 150 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#define A394575_SEG 65536

static uint32_t *A394575_pr = NULL;
static size_t A394575_prn = 0;
static uint64_t A394575_prlim = 0;

static uint64_t *A394575_cache = NULL;
static size_t A394575_ccount = 0, A394575_ccap = 0;
static uint64_t A394575_next_lo = 2;

static uint64_t *A394575_sA = NULL, *A394575_rA = NULL;
static uint64_t *A394575_sB = NULL, *A394575_rB = NULL;

static void A394575_ensure_primes(uint64_t need)
{
    if (A394575_prlim * A394575_prlim >= need) return;
    uint64_t lim = A394575_prlim ? A394575_prlim * 2 : 1024;
    while (lim * lim < need) lim *= 2;
    char *comp = (char *)calloc((size_t)lim + 1, 1);
    free(A394575_pr);
    A394575_pr = (uint32_t *)malloc(sizeof(uint32_t) * ((size_t)lim / 2 + 2));
    A394575_prn = 0;
    for (uint64_t i = 2; i <= lim; ++i) {
        if (!comp[i]) {
            A394575_pr[A394575_prn++] = (uint32_t)i;
            for (uint64_t j = i * i; j <= lim; j += i) comp[j] = 1;
        }
    }
    free(comp);
    A394575_prlim = lim;
}

/* sigma of lo .. lo+len-1 into s */
static void A394575_seg_sigma(uint64_t lo, size_t len, uint64_t *s, uint64_t *rem)
{
    uint64_t hi = lo + len - 1;
    for (size_t i = 0; i < len; ++i) { rem[i] = lo + i; s[i] = 1; }
    for (size_t j = 0; j < A394575_prn; ++j) {
        uint64_t p = A394575_pr[j];
        if (p * p > hi) break;
        uint64_t start = ((lo + p - 1) / p) * p;
        for (uint64_t m = start; m <= hi; m += p) {
            size_t i = (size_t)(m - lo);
            uint64_t r = rem[i], pk = 1, sum = 1;
            do { r /= p; pk *= p; sum += pk; } while (r % p == 0);
            rem[i] = r;
            s[i] *= sum;
        }
    }
    for (size_t i = 0; i < len; ++i)
        if (rem[i] > 1) s[i] *= rem[i] + 1;
}

static bool A394575_check(uint64_t k, uint64_t S)
{
    if (k < 3) return false;
    if (S < 2 * k + 4) return false;
    uint64_t diff = S - 2 * k;
    if (diff & 1ULL) return false;
    uint64_t d = diff / 2;
    if (d < 2 || d >= k) return false;
    if (d & 1ULL)
        return ((2 * k - 1) % d == 0) || ((2 * k + 1) % d == 0);
    if ((2 * k) % d != 0) return false;
    return (((2 * k) / d) & 1ULL) == 1;
}

static void A394575_process_segment(void)
{
    uint64_t lo = A394575_next_lo;
    size_t len = A394575_SEG;
    uint64_t hi = lo + len - 1;
    if (!A394575_sA) {
        A394575_sA = (uint64_t *)malloc(sizeof(uint64_t) * len);
        A394575_rA = (uint64_t *)malloc(sizeof(uint64_t) * len);
        A394575_sB = (uint64_t *)malloc(sizeof(uint64_t) * (2 * len + 3));
        A394575_rB = (uint64_t *)malloc(sizeof(uint64_t) * (2 * len + 3));
    }
    A394575_ensure_primes(2 * hi + 2);
    A394575_seg_sigma(lo, len, A394575_sA, A394575_rA);
    uint64_t blo = 2 * lo - 1;
    A394575_seg_sigma(blo, 2 * len + 1, A394575_sB, A394575_rB);
    for (size_t i = 0; i < len; ++i) {
        uint64_t k = lo + i;
        unsigned v = 0;
        uint64_t t = k;
        while ((t & 1ULL) == 0) { ++v; t >>= 1; }
        uint64_t p2 = (uint64_t)1 << (v + 1);
        uint64_t sigT = A394575_sA[i] / (p2 - 1);
        uint64_t s1 = A394575_sB[2 * i];
        uint64_t s3 = A394575_sB[2 * i + 2];
        uint64_t S = s1 + s3 + sigT * p2 - 6 * k - 2;
        if (A394575_check(k, S)) {
            if (A394575_ccount == A394575_ccap) {
                A394575_ccap = A394575_ccap ? A394575_ccap * 2 : 256;
                A394575_cache = (uint64_t *)realloc(A394575_cache,
                                                    sizeof(uint64_t) * A394575_ccap);
            }
            A394575_cache[A394575_ccount++] = k;
        }
    }
    A394575_next_lo = hi + 1;
}

seq_t a(idx_t n)
{
    while (A394575_ccount < (size_t)n)
        A394575_process_segment();
    return (seq_t)A394575_cache[n - 1];
}
