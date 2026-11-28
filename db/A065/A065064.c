/*
 * A065064  Numbers k such that A065608(k) = A065608(k+2).
 * https://oeis.org/A065064
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k such that sigma(k)-d(k) = sigma(k+2)-d(k+2); found
 *            by a segmented sieve of sigma and d over increasing k (search)
 * Range:     u8 n <= 4, u16 n <= 21, u32 n <= 200, u64 n <= 200,
 *            u128 n <= 200, big any n
 * Validated: full, pass, 200 terms through n = 200 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

#define A065064_SEG 65536

static uint32_t *A065064_primes = 0;
static size_t A065064_np = 0;
static uint64_t A065064_plim = 0;

static uint64_t *A065064_terms = 0;
static size_t A065064_cnt = 0, A065064_cap = 0;

static uint64_t A065064_next = 1;   /* next k to evaluate */
static uint64_t A065064_f1 = 0, A065064_f2 = 0; /* f(next-1), f(next-2) */

static uint64_t A065064_rem[A065064_SEG];
static uint64_t A065064_sig[A065064_SEG];
static uint32_t A065064_tau[A065064_SEG];

static void A065064_build_primes(uint64_t lim) {
    uint64_t i, j;
    unsigned char *c = (unsigned char *)calloc((size_t)(lim + 1), 1);
    size_t cnt = 0;
    if (!c) return;
    for (i = 2; i * i <= lim; i++)
        if (!c[i]) for (j = i * i; j <= lim; j += i) c[j] = 1;
    for (i = 2; i <= lim; i++) if (!c[i]) cnt++;
    free(A065064_primes);
    A065064_primes = (uint32_t *)malloc((cnt + 1) * sizeof(uint32_t));
    cnt = 0;
    for (i = 2; i <= lim; i++) if (!c[i]) A065064_primes[cnt++] = (uint32_t)i;
    A065064_np = cnt;
    A065064_plim = lim;
    free(c);
}

static void A065064_push(uint64_t k) {
    if (A065064_cnt == A065064_cap) {
        A065064_cap = A065064_cap ? A065064_cap * 2 : 256;
        A065064_terms = (uint64_t *)realloc(A065064_terms, A065064_cap * sizeof(uint64_t));
    }
    A065064_terms[A065064_cnt++] = k;
}

static void A065064_segment(void) {
    uint64_t L = A065064_next, H = L + A065064_SEG; /* [L, H) */
    uint64_t i;
    size_t pi;
    uint64_t need = 2;
    while (need * need < H) need++;
    if (need > A065064_plim) A065064_build_primes(need * 2 + 1000);
    for (i = 0; i < A065064_SEG; i++) {
        A065064_rem[i] = L + i;
        A065064_sig[i] = 1;
        A065064_tau[i] = 1;
    }
    for (pi = 0; pi < A065064_np; pi++) {
        uint64_t p = A065064_primes[pi];
        uint64_t j;
        if (p * p >= H) break;
        j = ((L + p - 1) / p) * p;
        for (; j < H; j += p) {
            size_t idx = (size_t)(j - L);
            uint64_t r = A065064_rem[idx], pe = 1, s = 1;
            uint32_t e = 0;
            while (r % p == 0) { r /= p; pe *= p; s += pe; e++; }
            A065064_rem[idx] = r;
            A065064_sig[idx] *= s;
            A065064_tau[idx] *= (e + 1);
        }
    }
    for (i = 0; i < A065064_SEG; i++) {
        uint64_t k = L + i, f;
        if (A065064_rem[i] > 1) {
            A065064_sig[i] *= (A065064_rem[i] + 1);
            A065064_tau[i] *= 2;
        }
        f = A065064_sig[i] - A065064_tau[i];
        if (k >= 3 && A065064_f2 == f) A065064_push(k - 2);
        A065064_f2 = A065064_f1;
        A065064_f1 = f;
    }
    A065064_next = H;
}

seq_t a(idx_t n) {
    while (A065064_cnt < (size_t)n) A065064_segment();
    return (seq_t)A065064_terms[(size_t)n - 1];
}
