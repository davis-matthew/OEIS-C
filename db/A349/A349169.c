/*
 * A349169  Numbers k such that k * gcd(sigma(k), A003961(k)) is equal to the
 *          odd part of {sigma(k) * gcd(k, A003961(k))}, where A003961 shifts
 *          the prime factorization one step towards larger primes, and sigma
 *          is the sum of divisors function.
 * https://oeis.org/A349169
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search, not a closed form. Terms are the odd k with, for every
 *            odd prime r, b = v_r(k), a = v_{prevprime(r)}(k) (that is,
 *            v_r(A003961(k))), s = v_r(sigma(k)): either (b <= a and s <= a)
 *            or (s = b > a). The program builds k one prime power at a time,
 *            smallest prime first, and stops early on a bran...
 * Range:     u8 n <= 3, u16 n <= 7, u32 n <= 38, u64 n <= 63, u128 n <= 63,
 *            big any n
 * Validated: full, pass, 63 terms through n = 63 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>

typedef unsigned __int128 a349_u128;

typedef struct { uint64_t r[96]; int s[96]; int ns; } a349_st;

static uint32_t *a349_pr = NULL;
static size_t a349_np = 0;
static uint64_t a349_plim = 0;

static uint64_t a349_N = 0;
static uint64_t *a349_found = NULL;
static size_t a349_nf = 0, a349_cap = 0;

static uint64_t a349_pp[48], a349_pn[48];
static int a349_pe[48];
static size_t a349_pidx[48];
static int a349_dep = 0;
static a349_st a349_S[50];

static uint64_t a349_mulm(uint64_t x, uint64_t y, uint64_t m) {
    return (uint64_t)((a349_u128)x * y % m);
}
static uint64_t a349_powm(uint64_t b, uint64_t e, uint64_t m) {
    uint64_t r = 1 % m;
    b %= m;
    while (e) { if (e & 1) r = a349_mulm(r, b, m); b = a349_mulm(b, b, m); e >>= 1; }
    return r;
}
static uint64_t a349_g(uint64_t x, uint64_t y) {
    while (y) { uint64_t t = x % y; x = y; y = t; }
    return x;
}
static bool a349_mr(uint64_t n) {
    static const uint64_t bs[12] = {2,3,5,7,11,13,17,19,23,29,31,37};
    uint64_t d, x;
    int s = 0, i, j;
    if (n < 2) return false;
    for (i = 0; i < 12; i++) { if (n % bs[i] == 0) return n == bs[i]; }
    d = n - 1;
    while ((d & 1) == 0) { d >>= 1; s++; }
    for (i = 0; i < 12; i++) {
        x = a349_powm(bs[i], d, n);
        if (x == 1 || x == n - 1) continue;
        for (j = 1; j < s; j++) { x = a349_mulm(x, x, n); if (x == n - 1) break; }
        if (j == s) return false;
    }
    return true;
}
static uint64_t a349_rho(uint64_t n) {
    uint64_t c;
    if ((n & 1) == 0) return 2;
    for (c = 1;; c++) {
        uint64_t y = 2, x = 2, g = 1, q = 1, ys = 2, r = 1, k, i, m = 128;
        do {
            x = y;
            for (i = 0; i < r; i++) y = (a349_mulm(y, y, n) + c) % n;
            k = 0;
            do {
                ys = y;
                for (i = 0; i < m && i < r - k; i++) {
                    y = (a349_mulm(y, y, n) + c) % n;
                    q = a349_mulm(q, x > y ? x - y : y - x, n);
                }
                g = a349_g(q, n);
                k += m;
            } while (k < r && g == 1);
            r *= 2;
        } while (g == 1);
        if (g == n) {
            do {
                ys = (a349_mulm(ys, ys, n) + c) % n;
                g = a349_g(x > ys ? x - ys : ys - x, n);
            } while (g == 1);
        }
        if (g != n) return g;
    }
}
static uint64_t a349_nextp(uint64_t q) {
    uint64_t t = (q < 2) ? 2 : ((q & 1) ? q + 2 : q + 1);
    if (q < 2) return 2;
    if (q == 2) return 3;
    while (!a349_mr(t)) t += 2;
    return t;
}
static uint64_t a349_isqrt(uint64_t x) {
    uint64_t r = 0, bit = (uint64_t)1 << 62;
    while (bit > x) bit >>= 2;
    while (bit) {
        if (x >= r + bit) { x -= r + bit; r = (r >> 1) + bit; }
        else r >>= 1;
        bit >>= 2;
    }
    return r;
}
static void a349_sieve(uint64_t lim) {
    char *comp;
    uint64_t i, j;
    size_t cnt = 0;
    if (lim <= a349_plim) return;
    comp = (char *)calloc((size_t)lim + 1, 1);
    for (i = 2; i <= lim; i++) {
        if (!comp[i]) { cnt++; for (j = i * i; j <= lim; j += i) comp[j] = 1; }
    }
    free(a349_pr);
    a349_pr = (uint32_t *)malloc(cnt * sizeof(uint32_t));
    a349_np = 0;
    for (i = 2; i <= lim; i++) if (!comp[i]) a349_pr[a349_np++] = (uint32_t)i;
    free(comp);
    a349_plim = lim;
}
static void a349_addf(a349_st *s, uint64_t r, int e) {
    int i;
    for (i = 0; i < s->ns; i++) if (s->r[i] == r) { s->s[i] += e; return; }
    if (s->ns < 96) { s->r[s->ns] = r; s->s[s->ns] = e; s->ns++; }
}
static void a349_facbig(a349_st *s, uint64_t x) {
    uint64_t d;
    if (x == 1) return;
    if (a349_mr(x)) { a349_addf(s, x, 1); return; }
    d = a349_rho(x);
    a349_facbig(s, d);
    a349_facbig(s, x / d);
}
static void a349_fac(a349_st *s, uint64_t x) {
    size_t i;
    while ((x & 1) == 0) x >>= 1;
    for (i = 1; i < a349_np; i++) {
        uint64_t p = a349_pr[i];
        if (p > 1000 || p * p > x) break;
        if (x % p == 0) {
            int e = 0;
            while (x % p == 0) { x /= p; e++; }
            a349_addf(s, p, e);
        }
    }
    if (x > 1) a349_facbig(s, x);
}
static void a349_copy(a349_st *t, const a349_st *s) {
    int i;
    t->ns = s->ns;
    for (i = 0; i < s->ns; i++) { t->r[i] = s->r[i]; t->s[i] = s->s[i]; }
}
static int a349_vk(uint64_t r) {
    int i;
    for (i = 0; i < a349_dep; i++) if (a349_pp[i] == r) return a349_pe[i];
    return 0;
}
static int a349_vprev(uint64_t r) {
    int i;
    for (i = 0; i < a349_dep; i++) if (a349_pn[i] == r) return a349_pe[i];
    return 0;
}
static bool a349_partial(const a349_st *s, uint64_t *qmax) {
    uint64_t p = a349_dep ? a349_pp[a349_dep - 1] : 2;
    uint64_t pn = a349_dep ? a349_pn[a349_dep - 1] : 3;
    int ep = a349_dep ? a349_pe[a349_dep - 1] : 0;
    int i;
    *qmax = UINT64_MAX;
    for (i = 0; i < s->ns; i++) {
        uint64_t r = s->r[i];
        int sv = s->s[i];
        if (r <= p) {
            int b = a349_vk(r), a = a349_vprev(r);
            int bound = b > a ? b : a;
            if (sv > bound) return false;
        } else {
            if (r == pn && sv <= ep) continue;
            if (r < *qmax) *qmax = r;
        }
    }
    return true;
}
static bool a349_full(const a349_st *s) {
    int i, j;
    for (i = 0; i < s->ns; i++) {
        int sv = s->s[i];
        int b = a349_vk(s->r[i]), a = a349_vprev(s->r[i]);
        if (!((b <= a && sv <= a) || (sv == b && b > a))) return false;
    }
    for (j = 0; j < a349_dep; j++) {
        int sv = 0;
        for (i = 0; i < s->ns; i++) if (s->r[i] == a349_pp[j]) { sv = s->s[i]; break; }
        if (sv == 0 && a349_pe[j] > a349_vprev(a349_pp[j])) return false;
    }
    return true;
}
static void a349_push(uint64_t k) {
    if (a349_nf == a349_cap) {
        size_t nc = a349_cap ? 2 * a349_cap : 256;
        a349_found = (uint64_t *)realloc(a349_found, nc * sizeof(uint64_t));
        a349_cap = nc;
    }
    a349_found[a349_nf++] = k;
}
static void a349_dfs(uint64_t c) {
    a349_st *s = &a349_S[a349_dep];
    uint64_t qmax, lim, p, pn, cands[100];
    size_t i, start;
    int nc = 0, j, jj;
    if (a349_full(s)) a349_push(c);
    a349_partial(s, &qmax);
    lim = a349_N / c;
    p = a349_dep ? a349_pp[a349_dep - 1] : 2;
    pn = a349_dep ? a349_pn[a349_dep - 1] : 3;
    start = a349_dep ? a349_pidx[a349_dep - 1] + 1 : 1;
    if (a349_dep < 46) {
        for (i = start; i + 1 < a349_np; i++) {
            uint64_t q = a349_pr[i], pw = q, sg = 1 + q;
            int e = 1;
            if (q > qmax) break;
            if (q > lim / q) break;
            for (;;) {
                a349_st *t = &a349_S[a349_dep + 1];
                uint64_t qm2;
                a349_copy(t, s);
                a349_fac(t, sg);
                a349_pp[a349_dep] = q; a349_pe[a349_dep] = e;
                a349_pn[a349_dep] = a349_pr[i + 1]; a349_pidx[a349_dep] = i;
                a349_dep++;
                if (a349_partial(t, &qm2)) a349_dfs(c * pw);
                a349_dep--;
                if (pw > lim / q) break;
                pw *= q; sg += pw; e++;
            }
        }
        /* final large prime q: c*q <= N < c*q*q */
        cands[nc++] = pn;
        for (j = 0; j < s->ns && nc < 100; j++) if (s->r[j] > p) cands[nc++] = s->r[j];
        for (j = 0; j < nc; j++) {
            uint64_t q = cands[j];
            bool dup = false;
            for (jj = 0; jj < j; jj++) if (cands[jj] == q) dup = true;
            if (dup || q <= p || q > lim || q <= lim / q || q > qmax) continue;
            {
                a349_st *t = &a349_S[a349_dep + 1];
                a349_copy(t, s);
                a349_fac(t, q + 1);
                a349_pp[a349_dep] = q; a349_pe[a349_dep] = 1;
                a349_pn[a349_dep] = a349_nextp(q); a349_pidx[a349_dep] = 0;
                a349_dep++;
                if (a349_full(t)) a349_push(c * q);
                a349_dep--;
            }
        }
    }
}
static int a349_cmp(const void *x, const void *y) {
    uint64_t u = *(const uint64_t *)x, v = *(const uint64_t *)y;
    return u < v ? -1 : (u > v ? 1 : 0);
}
static void a349_run(uint64_t N) {
    a349_N = N;
    a349_sieve(a349_isqrt(N) + 3000);
    a349_nf = 0;
    a349_dep = 0;
    a349_S[0].ns = 0;
    a349_dfs(1);
    qsort(a349_found, a349_nf, sizeof(uint64_t), a349_cmp);
}

seq_t a(idx_t n) {
    static uint64_t curN = 0;
    while (curN == 0 || a349_nf < (size_t)n) {
        uint64_t nN = curN ? curN * 4 : ((uint64_t)1 << 22);
        if (curN > ((uint64_t)1 << 60)) return (seq_t)0;
        curN = nN;
        a349_run(curN);
    }
    return (seq_t)a349_found[(size_t)n - 1];
}
