/*
 * A178492  Primitive elements of A006532, i.e., which are not product of
 *          earlier terms (> 1) in that sequence.
 * https://oeis.org/A178492
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   sieve the terms of A006532 (sigma(k) is a perfect square) in
 *            order; a(n) = n-th term x that cannot be written as x = d*(x/d)
 *            with both d and x/d in A006532 and 1 < d < x (search over the
 *            divisors of x)
 * Range:     u8 n <= 11, u16 n <= 650, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

static uint64_t *A006532_terms = NULL;
static size_t A006532_nterms = 0, A006532_tcap = 0;
static uint64_t A006532_next_lo = 1;

static uint32_t *A006532_primes = NULL;
static size_t A006532_nprimes = 0;
static uint64_t A006532_prime_lim = 0;

static uint64_t *A178492_prim = NULL;
static size_t A178492_nprim = 0, A178492_pcap = 0, A178492_pos = 0;

#define A006532_BLOCK 262144

static void A006532_ensure_primes(uint64_t lim) {
    if (lim <= A006532_prime_lim) return;
    uint64_t nl = A006532_prime_lim * 2;
    if (nl < lim) nl = lim;
    if (nl < 1024) nl = 1024;
    char *comp = (char *)calloc((size_t)nl + 1, 1);
    free(A006532_primes);
    A006532_primes = (uint32_t *)malloc(sizeof(uint32_t) * ((size_t)nl / 2 + 16));
    A006532_nprimes = 0;
    for (uint64_t i = 2; i <= nl; i++) {
        if (!comp[i]) {
            A006532_primes[A006532_nprimes++] = (uint32_t)i;
            for (uint64_t j = i * i; j <= nl; j += i) comp[j] = 1;
        }
    }
    free(comp);
    A006532_prime_lim = nl;
}

static uint64_t A006532_isqrt(uint64_t x) {
    uint64_t r = (uint64_t)sqrt((double)x);
    while (r > 0 && r * r > x) r--;
    while ((r + 1) * (r + 1) <= x) r++;
    return r;
}

static void A006532_push_term(uint64_t k) {
    if (A006532_nterms == A006532_tcap) {
        A006532_tcap = A006532_tcap ? A006532_tcap * 2 : 1024;
        A006532_terms = (uint64_t *)realloc(A006532_terms, sizeof(uint64_t) * A006532_tcap);
    }
    A006532_terms[A006532_nterms++] = k;
}

static void A006532_sieve_block(void) {
    static uint64_t rem[A006532_BLOCK], sig[A006532_BLOCK];
    uint64_t lo = A006532_next_lo, hi = lo + A006532_BLOCK;
    uint64_t top = hi - 1;
    uint64_t sq = A006532_isqrt(top);
    A006532_ensure_primes(sq + 1);
    for (size_t i = 0; i < A006532_BLOCK; i++) {
        rem[i] = lo + i;
        sig[i] = 1;
    }
    for (size_t pi = 0; pi < A006532_nprimes; pi++) {
        uint64_t p = A006532_primes[pi];
        if (p > sq) break;
        uint64_t start = ((lo + p - 1) / p) * p;
        for (uint64_t m = start; m < hi; m += p) {
            size_t idx = (size_t)(m - lo);
            uint64_t r = rem[idx], pe = 1, s = 1;
            while (r % p == 0) {
                r /= p;
                pe *= p;
                s += pe;
            }
            rem[idx] = r;
            sig[idx] *= s;
        }
    }
    for (size_t i = 0; i < A006532_BLOCK; i++) {
        uint64_t s = sig[i];
        if (rem[i] > 1) s *= rem[i] + 1;
        uint64_t r = A006532_isqrt(s);
        if (r * r == s) A006532_push_term(lo + i);
    }
    A006532_next_lo = hi;
}

static int A178492_inS(uint64_t v) {
    size_t lo = 0, hi = A006532_nterms;
    while (lo < hi) {
        size_t mid = (lo + hi) / 2;
        if (A006532_terms[mid] < v) lo = mid + 1; else hi = mid;
    }
    return lo < A006532_nterms && A006532_terms[lo] == v;
}

/* returns 1 if x (in S, > 1) is not d*(x/d) with d, x/d in S, 1 < d < x */
static int A178492_is_primitive(uint64_t x) {
    static uint64_t *divs = NULL;
    static size_t dcap = 0;
    uint64_t pr[20]; int ex[20]; int np = 0;
    uint64_t r = x;
    for (size_t i = 0; i < A006532_nprimes; i++) {
        uint64_t p = A006532_primes[i];
        if (p * p > r) break;
        if (r % p == 0) {
            int e = 0;
            while (r % p == 0) { r /= p; e++; }
            pr[np] = p; ex[np] = e; np++;
        }
    }
    if (r > 1) { pr[np] = r; ex[np] = 1; np++; }
    size_t D = 1;
    for (int i = 0; i < np; i++) D *= (size_t)(ex[i] + 1);
    if (D > dcap) {
        dcap = D * 2;
        divs = (uint64_t *)realloc(divs, sizeof(uint64_t) * dcap);
    }
    size_t cnt = 1;
    divs[0] = 1;
    for (int i = 0; i < np; i++) {
        size_t cur = cnt;
        uint64_t pe = 1;
        for (int e = 1; e <= ex[i]; e++) {
            pe *= pr[i];
            for (size_t k = 0; k < cur; k++) divs[cnt++] = divs[k] * pe;
        }
    }
    for (size_t i = 0; i < cnt; i++) {
        uint64_t d = divs[i];
        if (d <= 1 || d >= x) continue;
        uint64_t e = x / d;
        if (d > e) continue;
        if (A178492_inS(d) && A178492_inS(e)) return 0;
    }
    return 1;
}

seq_t a(idx_t n) {
    while (A178492_nprim < (size_t)n) {
        if (A178492_pos >= A006532_nterms) {
            A006532_sieve_block();
            continue;
        }
        uint64_t x = A006532_terms[A178492_pos++];
        int ok;
        if (x == 1) ok = 1;
        else ok = A178492_is_primitive(x);
        if (ok) {
            if (A178492_nprim == A178492_pcap) {
                A178492_pcap = A178492_pcap ? A178492_pcap * 2 : 1024;
                A178492_prim = (uint64_t *)realloc(A178492_prim, sizeof(uint64_t) * A178492_pcap);
            }
            A178492_prim[A178492_nprim++] = x;
        }
    }
    return (seq_t)A178492_prim[n - 1];
}
