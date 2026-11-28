/*
 * A179971  Positions of records in the sequence of harmonic means, i.e., in
 *          the sequence of rationals A099377(.)/A099378(.).
 * https://oeis.org/A179971
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th position m where H(m) = m*tau(m)/sigma(m) sets a new
 *            record. Computed by search: given the last record x, the next
 *            one is the smallest m > x with H(m) > H(x). This m is at most
 *            x*p0, where p0 is the smallest prime not dividing x. The search
 *            is a depth-first walk over factorizations th...
 * Range:     u8 n <= 25, u16 n <= 65, u32 n <= 186, u64 n <= 200,
 *            u128 n <= 200, big any n
 * Validated: full, pass, 200 terms through n = 200 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

typedef unsigned __int128 A179971_u128;

static uint32_t *A179971_P = NULL;
static size_t A179971_NP = 0;
static uint64_t A179971_PLIM = 0;

static uint64_t *A179971_rec = NULL;
static size_t A179971_cnt = 0, A179971_cap = 0;
static uint64_t A179971_lx = 1, A179971_ltau = 1, A179971_lsig = 1;

static uint64_t A179971_x;
static A179971_u128 A179971_Rn, A179971_Rd;
static double A179971_Rdbl;
static uint64_t A179971_best, A179971_bt, A179971_bs;

static void A179971_sieve_to(uint64_t lim)
{
    if (lim <= A179971_PLIM) return;
    if (lim < 2 * A179971_PLIM) lim = 2 * A179971_PLIM;
    if (lim < 1000) lim = 1000;
    unsigned char *c = (unsigned char *)calloc((size_t)lim + 1, 1);
    if (!c) abort();
    size_t cnt = 0;
    for (uint64_t i = 2; i <= lim; ++i) {
        if (c[i]) continue;
        ++cnt;
        for (uint64_t j = i * i; j <= lim; j += i) c[j] = 1;
    }
    free(A179971_P);
    A179971_P = (uint32_t *)malloc(cnt * sizeof(uint32_t));
    if (!A179971_P) abort();
    size_t k = 0;
    for (uint64_t i = 2; i <= lim; ++i)
        if (!c[i]) A179971_P[k++] = (uint32_t)i;
    free(c);
    A179971_NP = cnt;
    A179971_PLIM = lim;
}

static uint64_t A179971_isqrt(uint64_t v)
{
    uint64_t r = 0;
    uint64_t bit = (uint64_t)1 << 31;
    while (bit) {
        uint64_t t = r | bit;
        if ((A179971_u128)t * t <= v) r = t;
        bit >>= 1;
    }
    return r;
}

static uint64_t A179971_mulmod(uint64_t a, uint64_t b, uint64_t m)
{
    return (uint64_t)(((A179971_u128)a * b) % m);
}

static uint64_t A179971_powmod(uint64_t b, uint64_t e, uint64_t m)
{
    uint64_t r = 1;
    b %= m;
    while (e) {
        if (e & 1) r = A179971_mulmod(r, b, m);
        b = A179971_mulmod(b, b, m);
        e >>= 1;
    }
    return r;
}

static int A179971_isprime(uint64_t n)
{
    static const uint64_t bases[12] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    if (n < 2) return 0;
    for (int i = 0; i < 12; ++i) {
        if (n == bases[i]) return 1;
        if (n % bases[i] == 0) return 0;
    }
    uint64_t d = n - 1;
    int s = 0;
    while ((d & 1) == 0) { d >>= 1; ++s; }
    for (int i = 0; i < 12; ++i) {
        uint64_t x = A179971_powmod(bases[i], d, n);
        if (x == 1 || x == n - 1) continue;
        int ok = 0;
        for (int r = 1; r < s; ++r) {
            x = A179971_mulmod(x, x, n);
            if (x == n - 1) { ok = 1; break; }
        }
        if (!ok) return 0;
    }
    return 1;
}

/* Upper bound on tau(r) (> H(r)) for r <= Y with all prime factors >= P[i]. */
static double A179971_bnd(uint64_t Y, size_t i)
{
    uint64_t q = A179971_P[i];
    int k = 0;
    uint64_t t = 1;
    while (t <= Y / q) { t *= q; ++k; }
    int j = 0;
    uint64_t prod = 1;
    size_t idx = i;
    while (j < k) {
        if (idx >= A179971_NP) { j = k; break; }
        uint64_t pr = A179971_P[idx];
        if (prod > Y / pr) break;
        prod *= pr;
        ++j;
        ++idx;
    }
    if (j > k) j = k;
    if (j == 0) return 1.0;
    int base = k / j, rem = k % j;
    double b = 1.0;
    for (int u = 0; u < j; ++u) b *= (double)(base + 1 + (u < rem ? 1 : 0));
    return b;
}

static int A179971_beats(uint64_t n, uint64_t tau, uint64_t sig)
{
    A179971_u128 N = (A179971_u128)n * tau;
    return N * A179971_Rd > A179971_Rn * (A179971_u128)sig;
}

static void A179971_tail(uint64_t n, uint64_t tau, uint64_t sig, uint64_t plo, uint64_t Y)
{
    A179971_u128 N = (A179971_u128)n * tau;
    A179971_u128 A = 2 * N * A179971_Rd;
    A179971_u128 B = A179971_Rn * (A179971_u128)sig;
    if (A <= B) return;
    A179971_u128 pmin = B / (A - B) + 1;
    if (pmin > (A179971_u128)Y) return;
    uint64_t start = plo;
    if ((uint64_t)pmin > start) start = (uint64_t)pmin;
    uint64_t xb = A179971_x / n + 1;
    if (xb > start) start = xb;
    for (uint64_t p = start; p <= Y; ++p) {
        if (n * p >= A179971_best) return;
        if (A179971_isprime(p)) {
            A179971_best = n * p;
            A179971_bt = tau * 2;
            A179971_bs = sig * (p + 1);
            return;
        }
    }
}

static void A179971_dfs(uint64_t n, uint64_t tau, uint64_t sig, size_t i)
{
    if (n > A179971_x && n < A179971_best && A179971_beats(n, tau, sig)) {
        A179971_best = n;
        A179971_bt = tau;
        A179971_bs = sig;
    }
    double hd = (double)n * (double)tau / (double)sig;
    for (; i < A179971_NP; ++i) {
        uint64_t p = A179971_P[i];
        uint64_t Y = (A179971_best - 1) / n;
        if (p > Y) break;
        if ((A179971_u128)p * p > Y) {
            A179971_tail(n, tau, sig, p, Y);
            break;
        }
        if (hd * A179971_bnd(Y, i) < A179971_Rdbl * (1.0 - 1e-9)) break;
        uint64_t pe = p, s = 1 + p, e = 1;
        for (;;) {
            A179971_dfs(n * pe, tau * (e + 1), sig * s, i + 1);
            Y = (A179971_best - 1) / n;
            if (pe > Y / p) break;
            pe *= p;
            s += pe;
            ++e;
        }
    }
}

static void A179971_push(uint64_t v)
{
    if (A179971_cnt == A179971_cap) {
        A179971_cap = A179971_cap ? A179971_cap * 2 : 256;
        A179971_rec = (uint64_t *)realloc(A179971_rec, A179971_cap * sizeof(uint64_t));
        if (!A179971_rec) abort();
    }
    A179971_rec[A179971_cnt++] = v;
}

static void A179971_step(void)
{
    uint64_t x = A179971_lx;
    A179971_sieve_to(1000);
    uint64_t p0 = 2;
    for (size_t i = 0; i < A179971_NP; ++i) {
        if (x % A179971_P[i] != 0) { p0 = A179971_P[i]; break; }
    }
    uint64_t U = x * p0;
    A179971_sieve_to(2 * A179971_isqrt(U) + 10);
    A179971_x = x;
    A179971_Rn = (A179971_u128)x * A179971_ltau;
    A179971_Rd = (A179971_u128)A179971_lsig;
    A179971_Rdbl = (double)x * (double)A179971_ltau / (double)A179971_lsig;
    A179971_best = U + 1;
    A179971_bt = 0;
    A179971_bs = 0;
    A179971_dfs(1, 1, 1, 0);
    A179971_push(A179971_best);
    A179971_lx = A179971_best;
    A179971_ltau = A179971_bt;
    A179971_lsig = A179971_bs;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (A179971_cnt == 0) {
        A179971_push(1);
        A179971_lx = 1;
        A179971_ltau = 1;
        A179971_lsig = 1;
    }
    while (A179971_cnt < (size_t)n) A179971_step();
    return (seq_t)A179971_rec[(size_t)n - 1];
}
