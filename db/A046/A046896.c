/*
 * A046896  Square elements of A046895.
 * https://oeis.org/A046896
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, nice
 * Formula:   a(n) = n-th square among A046895(m) = 1 + Sum_{k=1..m} r4(k),
 *            where r4(k) = 8*sigma(k) for odd k and 24*sigma(oddpart(k)) for
 *            even k. Computed by scanning m = 0,1,2,... with a segmented
 *            multiplicative sieve for sigma(oddpart(k)), keeping a running
 *            floor(sqrt) to test for squares
 * Range:     u8 n <= 1, u16 n <= 4, u32 n <= 8, u64 n <= 20, u128 n <= 20,
 *            big any n
 * Validated: partial, pass, 21 terms through n = 20 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>

#define A046896_SEG (1u << 15)
#define A046896_MAXT 64

static uint32_t *A046896_pr = NULL;
static size_t A046896_npr = 0;

static uint64_t A046896_terms[A046896_MAXT];
static int A046896_cnt = 0;
static uint64_t A046896_cur = 1;   /* next k to process */
static uint64_t A046896_A = 1;     /* A046895(cur-1) */
static uint64_t A046896_s = 1;     /* floor(sqrt(A)) */
static uint64_t A046896_nxt = 4;   /* (s+1)^2 */

static uint64_t A046896_sig[A046896_SEG];
static uint32_t A046896_prod[A046896_SEG];

static void A046896_init_primes(void)
{
    const uint32_t LIM = 65536;
    unsigned char *comp = (unsigned char *)calloc(LIM + 1, 1);
    uint32_t i, j;
    A046896_pr = (uint32_t *)malloc(sizeof(uint32_t) * 7000);
    A046896_npr = 0;
    for (i = 3; i <= LIM; i += 2) {
        if (!comp[i]) {
            A046896_pr[A046896_npr++] = i;
            for (j = i * i; j <= LIM && j >= i; j += 2 * i) comp[j] = 1;
        }
    }
    free(comp);
}

static void A046896_segment(void)
{
    uint64_t L = A046896_cur;
    uint64_t hiMax = L + A046896_SEG - 1;
    uint64_t *sig = A046896_sig;
    uint32_t *prod = A046896_prod;
    size_t i, t;

    for (i = 0; i < A046896_SEG; ++i) { sig[i] = 1; prod[i] = 1; }

    for (t = 0; t < A046896_npr; ++t) {
        uint64_t p = A046896_pr[t];
        uint64_t k, q, sp;
        if (p * p > hiMax) break;
        k = ((L + p - 1) / p) * p;
        {
            uint64_t p1 = p + 1;
            uint32_t p32 = (uint32_t)p;
            for (; k <= hiMax; k += p) {
                size_t idx = (size_t)(k - L);
                sig[idx] *= p1;
                prod[idx] *= p32;
            }
        }
        sp = p + 1;
        for (q = p * p; q <= hiMax; q *= p) {
            uint64_t sn = sp * p + 1;
            for (k = ((L + q - 1) / q) * q; k <= hiMax; k += q) {
                size_t idx = (size_t)(k - L);
                sig[idx] = sig[idx] / sp * sn;
                prod[idx] *= (uint32_t)p;
            }
            sp = sn;
            if (q > hiMax / p) break;
        }
    }

    {
        uint64_t A = A046896_A, s = A046896_s, nxt = A046896_nxt;
        for (i = 0; i < A046896_SEG; ++i) {
            uint64_t k = L + i;
            uint32_t o = (uint32_t)(k >> __builtin_ctzll(k));
            uint32_t r = o / prod[i];
            uint64_t sg = sig[i];
            if (r > 1) sg *= (uint64_t)r + 1;
            A += (k & 1) ? 8 * sg : 24 * sg;
            while (A >= nxt) { ++s; nxt += 2 * s + 1; }
            if (A == nxt - 2 * s - 1) {
                if (A046896_cnt < A046896_MAXT)
                    A046896_terms[A046896_cnt++] = A;
            }
        }
        A046896_A = A; A046896_s = s; A046896_nxt = nxt;
    }
    A046896_cur = L + A046896_SEG;
}

seq_t a(idx_t n)
{
    if (n >= A046896_MAXT) return (seq_t)0;
    if (!A046896_pr) {
        A046896_init_primes();
        A046896_terms[0] = 1;   /* A046895(0) = 1 */
        A046896_cnt = 1;
    }
    while ((idx_t)A046896_cnt <= n) A046896_segment();
    return (seq_t)A046896_terms[n];
}
