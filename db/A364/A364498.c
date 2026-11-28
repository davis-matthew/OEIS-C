/*
 * A364498  Odd numbers k such that k divides A243071(k).
 * https://oeis.org/A364498
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   search over odd k: a(n) = n-th odd k with A243071(k) == 0 (mod
 *            k). For odd k = Product p_i^e_i (p_0=2, p_1=3, ...; p_r =
 *            gpf(k)), the binary expansion of A243071(k) from the LSB is: for
 *            i<r, e_i zeros then a 1; then e_r-1 zeros and a final 1. This is
 *            a few runs of 1-bits, so the value mod k is a...
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 10, u64 n <= 10, u128 n <= 10,
 *            big any n
 * Validated: partial, pass, 10 terms through n = 10 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define A364498_BLK 32768
#define A364498_MAXF 12
#define A364498_SMALL 1024

static uint64_t *A364498_bits = NULL;   /* bit i set <=> 2i+1 is prime */
static uint32_t *A364498_cnt = NULL;    /* primes counted in words before w */
static uint64_t A364498_plim = 0;

static uint16_t *A364498_tab = NULL;    /* 2^i mod p tables for odd p < 1024 */
static int A364498_off[A364498_SMALL];

static uint64_t *A364498_found = NULL;
static size_t A364498_nf = 0, A364498_fcap = 0;
static uint64_t A364498_next = 1;

static uint32_t A364498_fac[A364498_BLK][A364498_MAXF];
static unsigned char A364498_fc[A364498_BLK];

static void A364498_build_bits(uint64_t lim)
{
    uint64_t nbits = lim / 2 + 1, nw = nbits / 64 + 2, p, w;
    uint32_t c = 0;
    free(A364498_bits);
    free(A364498_cnt);
    A364498_bits = (uint64_t *)malloc((size_t)nw * sizeof(uint64_t));
    A364498_cnt = (uint32_t *)malloc((size_t)nw * sizeof(uint32_t));
    memset(A364498_bits, 0xFF, (size_t)nw * sizeof(uint64_t));
    A364498_bits[0] &= ~1ULL; /* 1 is not prime */
    for (p = 3; p * p <= lim; p += 2) {
        uint64_t i = p >> 1;
        if (A364498_bits[i >> 6] >> (i & 63) & 1ULL) {
            uint64_t j;
            for (j = (p * p) >> 1; j < nbits; j += p)
                A364498_bits[j >> 6] &= ~(1ULL << (j & 63));
        }
    }
    /* clear bits beyond nbits */
    for (w = nbits; w < nw * 64; w++)
        A364498_bits[w >> 6] &= ~(1ULL << (w & 63));
    for (w = 0; w < nw; w++) {
        A364498_cnt[w] = c;
        c += (uint32_t)__builtin_popcountll(A364498_bits[w]);
    }
    A364498_plim = lim;
}

static int A364498_isprime_odd(uint64_t q)
{
    uint64_t i = q >> 1;
    return (int)(A364498_bits[i >> 6] >> (i & 63) & 1ULL);
}

/* index of odd prime q (p_0 = 2, p_1 = 3, ...) = number of odd primes <= q */
static uint64_t A364498_pidx(uint64_t q)
{
    uint64_t i = q >> 1, w = i >> 6;
    uint64_t mask = ((i & 63) == 63) ? ~0ULL : ((2ULL << (i & 63)) - 1);
    return (uint64_t)A364498_cnt[w] + (uint64_t)__builtin_popcountll(A364498_bits[w] & mask);
}

static void A364498_build_tables(void)
{
    int p, total = 0;
    for (p = 0; p < A364498_SMALL; p++) A364498_off[p] = -1;
    for (p = 3; p < A364498_SMALL; p += 2) {
        int d, isp = 1;
        for (d = 3; d * d <= p; d += 2) if (p % d == 0) { isp = 0; break; }
        if (isp) { A364498_off[p] = total; total += p - 1; }
    }
    A364498_tab = (uint16_t *)malloc((size_t)total * sizeof(uint16_t));
    for (p = 3; p < A364498_SMALL; p += 2) {
        if (A364498_off[p] >= 0) {
            int i, v = 1;
            for (i = 0; i < p - 1; i++) {
                A364498_tab[A364498_off[p] + i] = (uint16_t)v;
                v = (v * 2) % p;
            }
        }
    }
}

static uint64_t A364498_pow2mod(uint64_t e, uint64_t m)
{
    uint64_t r = 1 % m, b = 2 % m;
    while (e) {
        if (e & 1) r = r * b % m;
        b = b * b % m;
        e >>= 1;
    }
    return r;
}

/* test k (odd, > 1) given its prime factors in increasing order */
static int A364498_test(uint64_t k, const uint64_t *pr, const unsigned *ex, int m)
{
    uint64_t rs[64], rl[64], pos = 0, prev = 0;
    int nr = 0, t, i;
    for (t = 0; t < m; t++) {
        uint64_t I = A364498_pidx(pr[t]);
        uint64_t L = I - prev;
        if (L) {
            if (nr > 0 && rs[nr - 1] + rl[nr - 1] == pos) rl[nr - 1] += L;
            else { rs[nr] = pos; rl[nr] = L; nr++; }
            pos += L;
        }
        if (t < m - 1) pos += ex[t];
        else pos += ex[t] - 1;
        if (nr > 0 && rs[nr - 1] + rl[nr - 1] == pos) rl[nr - 1] += 1;
        else { rs[nr] = pos; rl[nr] = 1; nr++; }
        pos += 1;
        prev = I + 1;
    }
    /* quick filter on small prime factors */
    for (t = 0; t < m; t++) {
        uint64_t p = pr[t];
        if (p < A364498_SMALL) {
            const uint16_t *T = A364498_tab + A364498_off[p];
            uint64_t s = 0, ph = p - 1;
            for (i = 0; i < nr; i++) {
                s += T[(rs[i] + rl[i]) % ph];
                s += p - T[rs[i] % ph];
            }
            if (s % p) return 0;
        }
    }
    /* full check mod k: X = sum (2^(s+L) - 2^s) */
    {
        uint64_t cur = 1 % k, last = 0, acc = 0;
        for (i = 0; i < nr; i++) {
            uint64_t b1 = rs[i], b2 = rs[i] + rl[i];
            cur = cur * A364498_pow2mod(b1 - last, k) % k; last = b1;
            acc = (acc + k - cur) % k;
            cur = cur * A364498_pow2mod(b2 - last, k) % k; last = b2;
            acc = (acc + cur) % k;
        }
        return acc == 0;
    }
}

static void A364498_push(uint64_t k)
{
    if (A364498_nf >= A364498_fcap) {
        A364498_fcap = A364498_fcap ? A364498_fcap * 2 : 64;
        A364498_found = (uint64_t *)realloc(A364498_found, A364498_fcap * sizeof(uint64_t));
    }
    A364498_found[A364498_nf++] = k;
}

static void A364498_block(void)
{
    uint64_t lo = A364498_next, end = lo + 2 * (uint64_t)A364498_BLK, p, k;
    if (end > A364498_plim) {
        uint64_t nl = A364498_plim ? A364498_plim : (1ULL << 20);
        while (nl < end) nl *= 2;
        A364498_build_bits(nl);
    }
    memset(A364498_fc, 0, sizeof(A364498_fc));
    for (p = 3; p * p < end; p += 2) {
        uint64_t mlt;
        if (!A364498_isprime_odd(p)) continue;
        mlt = ((lo + p - 1) / p) * p;
        if ((mlt & 1ULL) == 0) mlt += p;
        for (; mlt < end; mlt += 2 * p) {
            size_t j = (size_t)((mlt - lo) >> 1);
            if (A364498_fc[j] < A364498_MAXF)
                A364498_fac[j][A364498_fc[j]++] = (uint32_t)p;
        }
    }
    for (k = lo; k < end; k += 2) {
        size_t j = (size_t)((k - lo) >> 1);
        uint64_t pr[A364498_MAXF + 2];
        unsigned ex[A364498_MAXF + 2];
        int m = 0, t;
        uint64_t rem = k;
        if (k == 1) { A364498_push(1); continue; }
        for (t = 0; t < A364498_fc[j]; t++) {
            uint64_t q = A364498_fac[j][t];
            unsigned e = 0;
            while (rem % q == 0) { rem /= q; e++; }
            pr[m] = q; ex[m] = e; m++;
        }
        if (rem > 1) { pr[m] = rem; ex[m] = 1; m++; }
        if (A364498_test(k, pr, ex, m)) A364498_push(k);
    }
    A364498_next = end;
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    if (!A364498_tab) A364498_build_tables();
    while (A364498_nf < (size_t)n) A364498_block();
    return (seq_t)A364498_found[n - 1];
}
