/*
 * A255172  Integers k such that A072473(k) = A072473(k+1) = A072473(k+2) =
 *          A072473(k+3).
 * https://oeis.org/A255172
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search -- k such that A072473(k) = A072473(k+1) = A072473(k+2) =
 *            A072473(k+3), where A072473(k) = prime(2k) - prime(k); primes
 *            are streamed by an incremental segmented sieve (two cursors, at
 *            prime(k) and prime(2k))
 * Range:     u8 n <= 1, u16 n <= 10, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 967 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define A255172_SEG ((uint64_t)1 << 19)   /* numbers per segment */

/* ---- shared base primes (odd primes) ---- */
static uint32_t *A255172_bp = NULL;
static size_t A255172_bpn = 0;
static uint64_t A255172_bplim = 0;

static void A255172_base(uint64_t lim)
{
    if (lim <= A255172_bplim) return;
    uint64_t L = A255172_bplim ? A255172_bplim : 1024;
    while (L < lim) L *= 2;
    unsigned char *s = (unsigned char *)calloc((size_t)L + 1, 1);
    if (!s) abort();
    for (uint64_t i = 2; i * i <= L; i++)
        if (!s[i])
            for (uint64_t j = i * i; j <= L; j += i) s[j] = 1;
    free(A255172_bp);
    size_t cnt = 0;
    for (uint64_t i = 3; i <= L; i += 2) if (!s[i]) cnt++;
    A255172_bp = (uint32_t *)malloc((cnt + 1) * sizeof(uint32_t));
    if (!A255172_bp) abort();
    A255172_bpn = 0;
    for (uint64_t i = 3; i <= L; i += 2) if (!s[i]) A255172_bp[A255172_bpn++] = (uint32_t)i;
    free(s);
    A255172_bplim = L;
}

/* ---- segmented prime generator ---- */
typedef struct {
    uint64_t lo;
    unsigned char *bits;   /* bits[i] != 0 => lo+2i+1 composite */
    uint64_t pos;
    int started;           /* 0: nothing returned yet; 1: returned 2 */
    int have_seg;
} A255172_gen;

static void A255172_fill(A255172_gen *g)
{
    uint64_t lo = g->lo, hi = lo + A255172_SEG;
    uint64_t r = 1;
    while (r * r < hi) r++;
    A255172_base(r);
    memset(g->bits, 0, (size_t)(A255172_SEG / 2));
    if (lo == 0) g->bits[0] = 1; /* 1 is not prime */
    for (size_t t = 0; t < A255172_bpn; t++) {
        uint64_t p = A255172_bp[t];
        if (p * p >= hi) break;
        uint64_t st = p * p;
        if (st < lo) {
            st = ((lo + p - 1) / p) * p;
            if (!(st & 1)) st += p;
        }
        for (uint64_t j = st; j < hi; j += 2 * p)
            g->bits[(j - lo - 1) >> 1] = 1;
    }
    g->pos = 0;
    g->have_seg = 1;
}

static uint64_t A255172_next(A255172_gen *g)
{
    if (!g->started) { g->started = 1; return 2; }
    if (!g->bits) {
        g->bits = (unsigned char *)malloc((size_t)(A255172_SEG / 2));
        if (!g->bits) abort();
        g->lo = 0;
        A255172_fill(g);
    }
    for (;;) {
        while (g->pos < A255172_SEG / 2) {
            uint64_t i = g->pos++;
            if (!g->bits[i]) return g->lo + 2 * i + 1;
        }
        g->lo += A255172_SEG;
        A255172_fill(g);
    }
}

/* ---- search state ---- */
static uint64_t *A255172_terms = NULL;
static size_t A255172_cnt = 0, A255172_cap = 0;
static A255172_gen A255172_g1, A255172_g2;
static int A255172_init = 0;
static uint64_t A255172_k, A255172_p1, A255172_p2, A255172_prev, A255172_run;

static void A255172_push(uint64_t v)
{
    if (A255172_cnt == A255172_cap) {
        A255172_cap = A255172_cap ? A255172_cap * 2 : 256;
        A255172_terms = (uint64_t *)realloc(A255172_terms, A255172_cap * sizeof(uint64_t));
        if (!A255172_terms) abort();
    }
    A255172_terms[A255172_cnt++] = v;
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    if (!A255172_init) {
        A255172_init = 1;
        memset(&A255172_g1, 0, sizeof(A255172_g1));
        memset(&A255172_g2, 0, sizeof(A255172_g2));
        A255172_k = 1;
        A255172_p1 = A255172_next(&A255172_g1);      /* prime(1) */
        (void)A255172_next(&A255172_g2);             /* prime(1) */
        A255172_p2 = A255172_next(&A255172_g2);      /* prime(2) */
        A255172_prev = A255172_p2 - A255172_p1;
        A255172_run = 1;
    }
    while (A255172_cnt < (size_t)n) {
        A255172_k++;
        A255172_p1 = A255172_next(&A255172_g1);
        (void)A255172_next(&A255172_g2);
        A255172_p2 = A255172_next(&A255172_g2);
        uint64_t d = A255172_p2 - A255172_p1;
        if (d == A255172_prev) A255172_run++; else A255172_run = 1;
        A255172_prev = d;
        if (A255172_run >= 4) A255172_push(A255172_k - 3);
    }
    return (seq_t)A255172_terms[n - 1];
}
