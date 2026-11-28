/*
 * A333578  Numbers k such that a division occurs in A330139(k).
 * https://oeis.org/A333578
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = n-th k >= 3 with A330139(k-1) + A330139(k-2) == 0 (mod
 *            k). Search: between divisions A330139 follows a Fibonacci
 *            recurrence, so for each prime p we walk the residues of A330139
 *            at multiples of p modulo p^E and sieve the k whose every
 *            prime-power part divides the term. A division by D repla...
 * Range:     u8 n <= 4, u16 n <= 5, u32 n <= 8, u64 n <= 8, u128 n <= 8,
 *            big any n
 * Validated: partial, pass, 8 terms through n = 8 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    uint64_t m, bi, x, y, fp, fp1, wa, wb, wk;
    uint32_t p, E;
} A333578_ps;

static A333578_ps *A333578_P = NULL;
static size_t A333578_np = 0, A333578_pcap = 0;
static uint64_t A333578_limit = 0;
static uint64_t *A333578_div = NULL;          /* divisions found (also the terms) */
static size_t A333578_nd = 0, A333578_dcap = 0;
static uint64_t A333578_dlast = 2;            /* last division index (2 = start) */
static uint64_t A333578_cur = 3;              /* next k to examine */
static uint64_t *A333578_rem = NULL;
static size_t A333578_remcap = 0;

static uint64_t A333578_mm(uint64_t a, uint64_t b, uint64_t m, uint64_t bi)
{
    if (m < 4294967296ULL) {
        uint64_t x = a * b;
        uint64_t q = (uint64_t)(((unsigned __int128)x * bi) >> 64);
        uint64_t r = x - q * m;
        while (r >= m) r -= m;
        return r;
    }
    return (uint64_t)((unsigned __int128)a * b % m);
}
static uint64_t A333578_am(uint64_t a, uint64_t b, uint64_t m)
{
    return a >= m - b ? a - (m - b) : a + b;
}
static uint64_t A333578_sm(uint64_t a, uint64_t b, uint64_t m)
{
    return a >= b ? a - b : a + (m - b);
}
static void A333578_fib(uint64_t n, uint64_t m, uint64_t bi, uint64_t *fn, uint64_t *fn1)
{
    uint64_t a = 0, b = 1 % m;
    int top = 63;
    while (top >= 0 && !((n >> top) & 1)) top--;
    for (int i = top; i >= 0; i--) {
        uint64_t c = A333578_mm(a, A333578_sm(A333578_am(b, b, m), a, m), m, bi);
        uint64_t d = A333578_am(A333578_mm(a, a, m, bi), A333578_mm(b, b, m, bi), m);
        if ((n >> i) & 1) { a = d; b = A333578_am(c, d, m); }
        else { a = c; b = d; }
    }
    *fn = a; *fn1 = b;
}
static uint64_t A333578_inv(uint64_t a, uint64_t m)
{
    __int128 t = 0, nt = 1, r = (__int128)m, nr = (__int128)(a % m);
    while (nr != 0) {
        __int128 q = r / nr, tmp;
        tmp = t - q * nt; t = nt; nt = tmp;
        tmp = r - q * nr; r = nr; nr = tmp;
    }
    if (t < 0) t += (__int128)m;
    return (uint64_t)t;
}

static void A333578_jump(A333578_ps *s, uint64_t from)
{
    uint64_t p = s->p;
    uint64_t k0 = ((from + p - 1) / p) * p;
    uint64_t f0, f1, f2, m = s->m, bi = s->bi;
    A333578_fib(k0 - A333578_dlast, m, bi, &f0, &f1);
    f2 = A333578_am(f0, f1, m);
    s->wa = A333578_am(A333578_mm(s->y, f1, m, bi), A333578_mm(s->x, f0, m, bi), m);
    s->wb = A333578_am(A333578_mm(s->y, f2, m, bi), A333578_mm(s->x, f1, m, bi), m);
    s->wk = k0;
}

static void A333578_init(A333578_ps *s)
{
    uint64_t p = s->p, m = p;
    uint32_t E = 1;
    while (m <= A333578_limit / p) { m *= p; E++; }
    uint64_t M = m;
    for (size_t i = 0; i < A333578_nd; i++) {
        uint64_t t = A333578_div[i];
        while (t % p == 0) { t /= p; M *= p; }
    }
    uint64_t curM = M, bi = ~0ULL / curM;
    uint64_t cx = 1 % curM, cy = 1 % curM, cd = 2;
    for (size_t i = 0; i < A333578_nd; i++) {
        uint64_t D = A333578_div[i], f0, f1, fm1, S, pm;
        A333578_fib(D - cd, curM, bi, &f0, &f1);
        fm1 = A333578_sm(f1, f0, curM);
        S = A333578_am(A333578_mm(cy, f1, curM, bi), A333578_mm(cx, f0, curM, bi), curM);
        pm = A333578_am(A333578_mm(cy, f0, curM, bi), A333578_mm(cx, fm1, curM, bi), curM);
        uint64_t t = D, pt = 1;
        while (t % p == 0) { t /= p; pt *= p; }
        uint64_t newM = curM / pt;
        uint64_t nbi = ~0ULL / newM;
        uint64_t Sr = (S / pt) % newM;
        cy = A333578_mm(Sr, A333578_inv(t % newM, newM), newM, nbi);
        cx = pm % newM;
        curM = newM; bi = nbi; cd = D;
    }
    s->m = m; s->bi = ~0ULL / m; s->E = E;
    s->x = cx % m; s->y = cy % m;
    A333578_fib(p, m, s->bi, &s->fp, &s->fp1);
    A333578_jump(s, A333578_cur);
}

static void A333578_ensure(uint64_t hi)
{
    if (hi <= A333578_limit + 1 && A333578_np > 0) return;
    uint64_t old = A333578_limit;
    uint64_t nl = old + old / 4;
    if (nl < hi + 16) nl = hi + 16;
    unsigned char *sv = (unsigned char *)malloc((size_t)nl + 1);
    memset(sv, 1, (size_t)nl + 1);
    sv[0] = 0; sv[1] = 0;
    for (uint64_t i = 2; i * i <= nl; i++)
        if (sv[i]) for (uint64_t j = i * i; j <= nl; j += i) sv[j] = 0;
    A333578_limit = nl;
    /* upgrade exponents of small primes */
    for (size_t i = 0; i < A333578_np; i++) {
        A333578_ps *s = &A333578_P[i];
        uint64_t p = s->p;
        if (s->m <= nl / p) A333578_init(s);
        else if (p * p > nl) break;
    }
    for (uint64_t q = old + 1; q <= nl; q++) {
        if (!sv[q]) continue;
        if (A333578_np == A333578_pcap) {
            A333578_pcap = A333578_pcap ? A333578_pcap * 2 : 1024;
            A333578_P = (A333578_ps *)realloc(A333578_P, A333578_pcap * sizeof(A333578_ps));
        }
        A333578_ps *s = &A333578_P[A333578_np++];
        s->p = (uint32_t)q;
        A333578_init(s);
    }
    free(sv);
}

static void A333578_division(uint64_t D)
{
    if (A333578_nd == A333578_dcap) {
        A333578_dcap = A333578_dcap ? A333578_dcap * 2 : 16;
        A333578_div = (uint64_t *)realloc(A333578_div, A333578_dcap * sizeof(uint64_t));
    }
    A333578_div[A333578_nd++] = D;
    uint64_t dold = A333578_dlast;
    for (size_t i = 0; i < A333578_np; i++) {
        A333578_ps *s = &A333578_P[i];
        if (D % s->p == 0) continue;
        uint64_t m = s->m, bi = s->bi, f0, f1, fm1, S, pm;
        A333578_fib(D - dold, m, bi, &f0, &f1);
        fm1 = A333578_sm(f1, f0, m);
        S = A333578_am(A333578_mm(s->y, f1, m, bi), A333578_mm(s->x, f0, m, bi), m);
        pm = A333578_am(A333578_mm(s->y, f0, m, bi), A333578_mm(s->x, fm1, m, bi), m);
        s->y = A333578_mm(S, A333578_inv(D % m, m), m, bi);
        s->x = pm;
    }
    A333578_dlast = D;
    A333578_cur = D + 1;
    for (size_t i = 0; i < A333578_np; i++) {
        A333578_ps *s = &A333578_P[i];
        if (D % s->p == 0) A333578_init(s);
        else A333578_jump(s, A333578_cur);
    }
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    while (A333578_nd < (size_t)n) {
        uint64_t lo = A333578_cur;
        uint64_t B = lo < (1ULL << 20) ? lo : (1ULL << 20);
        uint64_t hi = lo + B;
        A333578_ensure(hi);
        if (A333578_remcap < B) {
            A333578_remcap = B;
            A333578_rem = (uint64_t *)realloc(A333578_rem, B * sizeof(uint64_t));
        }
        for (uint64_t i = 0; i < B; i++) A333578_rem[i] = lo + i;
        for (size_t i = 0; i < A333578_np; i++) {
            A333578_ps *s = &A333578_P[i];
            uint64_t p = s->p;
            if (p >= hi) break;
            uint64_t k = s->wk;
            if (k >= hi) continue;
            uint64_t m = s->m, bi = s->bi, fp = s->fp, fp1 = s->fp1;
            uint64_t fpm1 = A333578_sm(fp1, fp, m);
            uint64_t wa = s->wa, wb = s->wb;
            while (k < hi) {
                uint64_t t = k / p, pe = p;
                while (t % p == 0) { t /= p; pe *= p; }
                if (wa % pe == 0) A333578_rem[k - lo] /= pe;
                uint64_t na = A333578_am(A333578_mm(wb, fp, m, bi), A333578_mm(wa, fpm1, m, bi), m);
                uint64_t nb = A333578_am(A333578_mm(wb, fp1, m, bi), A333578_mm(wa, fp, m, bi), m);
                wa = na; wb = nb;
                k += p;
            }
            s->wa = wa; s->wb = wb; s->wk = k;
        }
        uint64_t D = 0;
        for (uint64_t i = 0; i < B; i++)
            if (A333578_rem[i] == 1) { D = lo + i; break; }
        if (D) A333578_division(D);
        else A333578_cur = hi;
    }
    return (seq_t)A333578_div[n - 1];
}
