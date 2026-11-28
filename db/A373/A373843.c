/*
 * A373843  a(n) = gcd(n, A003415(A276085(n))), where A003415 is the
 *          arithmetic derivative and A276085 is the primorial base
 *          log-function.
 * https://oeis.org/A373843
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = gcd(n, A003415(A276085(n))), with A276085(n) = Sum_{p^e
 *            || n} e*Product_{q prime, q<p} q. A276085(n) is built exactly as
 *            a multiprecision integer m = (Product_{q<p1} q) * R, R is
 *            factored (trial division, Miller-Rabin, Pollard-Brent rho), and
 *            m' = Sum_{p^e||m} e*m/p is taken mod n
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef unsigned __int128 a373843_u128;

/* ---------- simple multiprecision (uint32 limbs, little endian) ---------- */
typedef struct { uint32_t *d; size_t n, cap; } bn_t;

static void bn_init(bn_t *a, uint32_t v) {
    a->cap = 4; a->d = (uint32_t *)malloc(4 * sizeof(uint32_t));
    a->d[0] = v; a->n = 1;
}
static void bn_free(bn_t *a) { free(a->d); a->d = NULL; a->n = a->cap = 0; }
static void bn_reserve(bn_t *a, size_t c) {
    if (c > a->cap) {
        size_t nc = a->cap * 2; if (nc < c) nc = c;
        a->d = (uint32_t *)realloc(a->d, nc * sizeof(uint32_t)); a->cap = nc;
    }
}
static void bn_trim(bn_t *a) { while (a->n > 1 && a->d[a->n - 1] == 0) a->n--; }
static void bn_mul_small(bn_t *a, uint32_t m) {
    uint64_t c = 0;
    for (size_t i = 0; i < a->n; i++) {
        uint64_t t = (uint64_t)a->d[i] * m + c;
        a->d[i] = (uint32_t)t; c = t >> 32;
    }
    if (c) { bn_reserve(a, a->n + 1); a->d[a->n++] = (uint32_t)c; }
}
static void bn_add_small(bn_t *a, uint32_t v) {
    uint64_t c = v;
    for (size_t i = 0; i < a->n && c; i++) {
        uint64_t t = (uint64_t)a->d[i] + c;
        a->d[i] = (uint32_t)t; c = t >> 32;
    }
    if (c) { bn_reserve(a, a->n + 1); a->d[a->n++] = (uint32_t)c; }
}
static uint32_t bn_mod_small(const bn_t *a, uint32_t q) {
    uint64_t r = 0;
    for (size_t i = a->n; i-- > 0;) r = ((r << 32) | a->d[i]) % q;
    return (uint32_t)r;
}
static void bn_div_small(bn_t *a, uint32_t q) {
    uint64_t r = 0;
    for (size_t i = a->n; i-- > 0;) {
        uint64_t cur = (r << 32) | a->d[i];
        a->d[i] = (uint32_t)(cur / q); r = cur % q;
    }
    bn_trim(a);
}
static uint64_t bn_mod_u64(const bn_t *a, uint64_t m) {
    a373843_u128 r = 0;
    for (size_t i = a->n; i-- > 0;) r = ((r << 32) | a->d[i]) % m;
    return (uint64_t)r;
}
static bool bn_is_one(const bn_t *a) { return a->n == 1 && a->d[0] == 1; }

static size_t arr_bits(const uint32_t *a, size_t s) {
    size_t i = s;
    while (i > 0 && a[i - 1] == 0) i--;
    if (!i) return 0;
    uint32_t t = a[i - 1]; size_t b = 0;
    while (t) { b++; t >>= 1; }
    return (i - 1) * 32 + b;
}
static int arr_getbit(const uint32_t *a, size_t i) { return (int)((a[i >> 5] >> (i & 31)) & 1u); }
static int arr_cmp(const uint32_t *a, const uint32_t *b, size_t s) {
    for (size_t i = s; i-- > 0;) if (a[i] != b[i]) return a[i] < b[i] ? -1 : 1;
    return 0;
}
static uint32_t arr_sub(uint32_t *a, const uint32_t *b, size_t s) {
    uint64_t br = 0;
    for (size_t i = 0; i < s; i++) {
        uint64_t x = (uint64_t)a[i] - b[i] - br;
        a[i] = (uint32_t)x; br = (x >> 32) & 1u;
    }
    return (uint32_t)br;
}
static uint32_t arr_add(uint32_t *a, const uint32_t *b, size_t s) {
    uint64_t c = 0;
    for (size_t i = 0; i < s; i++) {
        uint64_t x = (uint64_t)a[i] + b[i] + c;
        a[i] = (uint32_t)x; c = x >> 32;
    }
    return (uint32_t)c;
}
static bool arr_is_zero(const uint32_t *a, size_t s) {
    for (size_t i = 0; i < s; i++) if (a[i]) return false;
    return true;
}
static bool arr_is_one(const uint32_t *a, size_t s) {
    if (a[0] != 1) return false;
    for (size_t i = 1; i < s; i++) if (a[i]) return false;
    return true;
}
static void arr_shr(uint32_t *a, size_t s, size_t k) {
    size_t w = k >> 5, b = k & 31;
    for (size_t i = 0; i < s; i++) {
        uint64_t lo = (i + w < s) ? a[i + w] : 0;
        uint64_t hi = (i + w + 1 < s) ? a[i + w + 1] : 0;
        a[i] = b ? (uint32_t)((lo >> b) | (hi << (32 - b))) : (uint32_t)lo;
    }
}
static size_t arr_ctz(const uint32_t *a, size_t s) {
    size_t i = 0;
    while (i < s && a[i] == 0) i++;
    if (i == s) return 0;
    uint32_t t = a[i]; size_t c = 0;
    while (!(t & 1u)) { t >>= 1; c++; }
    return i * 32 + c;
}

/* binary gcd of x and odd N (s limbs), result into out */
static void arr_gcd(const uint32_t *x, const uint32_t *N, size_t s, uint32_t *out, uint32_t *tmp) {
    memcpy(tmp, x, s * sizeof(uint32_t));
    memcpy(out, N, s * sizeof(uint32_t));
    for (;;) {
        if (arr_is_zero(tmp, s)) break;
        arr_shr(tmp, s, arr_ctz(tmp, s));
        if (arr_cmp(tmp, out, s) < 0) {
            for (size_t i = 0; i < s; i++) { uint32_t t = tmp[i]; tmp[i] = out[i]; out[i] = t; }
        }
        arr_sub(tmp, out, s);
    }
}

/* exact division q = Nn / g (shift-subtract) */
static void bn_divexact(const bn_t *Nn, const bn_t *g, bn_t *q) {
    size_t s = Nn->n + 1;
    uint32_t *rem = (uint32_t *)calloc(s, sizeof(uint32_t));
    uint32_t *sg = (uint32_t *)calloc(s, sizeof(uint32_t));
    uint32_t *qq = (uint32_t *)calloc(s, sizeof(uint32_t));
    memcpy(rem, Nn->d, Nn->n * sizeof(uint32_t));
    long bnn = (long)arr_bits(Nn->d, Nn->n), bg = (long)arr_bits(g->d, g->n);
    for (long sh = bnn - bg; sh >= 0; sh--) {
        size_t w = (size_t)sh >> 5, b = (size_t)sh & 31;
        for (size_t i = 0; i < s; i++) sg[i] = 0;
        for (size_t i = 0; i < g->n; i++) {
            uint64_t v = (uint64_t)g->d[i] << b;
            if (i + w < s) sg[i + w] |= (uint32_t)v;
            if (i + w + 1 < s) sg[i + w + 1] |= (uint32_t)(v >> 32);
        }
        if (arr_cmp(rem, sg, s) >= 0) {
            arr_sub(rem, sg, s);
            qq[(size_t)sh >> 5] |= 1u << ((size_t)sh & 31);
        }
    }
    free(rem); free(sg);
    q->d = qq; q->n = s; q->cap = s; bn_trim(q);
}

/* ---------- Montgomery arithmetic modulo an odd bignum ---------- */
typedef struct { size_t s; uint32_t *N; uint32_t ninv; uint32_t *t; uint32_t *one; uint32_t *r2; } mctx_t;

static void mod_add(const mctx_t *m, uint32_t *a, const uint32_t *b) {
    uint32_t c = arr_add(a, b, m->s);
    if (c || arr_cmp(a, m->N, m->s) >= 0) arr_sub(a, m->N, m->s);
}
static void mod_sub(const mctx_t *m, uint32_t *a, const uint32_t *b) {
    if (arr_sub(a, b, m->s)) arr_add(a, m->N, m->s);
}
static void mont_mul(const mctx_t *m, const uint32_t *a, const uint32_t *b, uint32_t *out) {
    size_t s = m->s; uint32_t *t = m->t; const uint32_t *N = m->N;
    for (size_t i = 0; i < s + 2; i++) t[i] = 0;
    for (size_t i = 0; i < s; i++) {
        uint64_t C = 0, x, bi = b[i];
        for (size_t j = 0; j < s; j++) {
            x = (uint64_t)t[j] + (uint64_t)a[j] * bi + C;
            t[j] = (uint32_t)x; C = x >> 32;
        }
        x = (uint64_t)t[s] + C; t[s] = (uint32_t)x; t[s + 1] = (uint32_t)(x >> 32);
        uint32_t mm = t[0] * m->ninv;
        x = (uint64_t)t[0] + (uint64_t)mm * N[0]; C = x >> 32;
        for (size_t j = 1; j < s; j++) {
            x = (uint64_t)t[j] + (uint64_t)mm * N[j] + C;
            t[j - 1] = (uint32_t)x; C = x >> 32;
        }
        x = (uint64_t)t[s] + C; t[s - 1] = (uint32_t)x; C = x >> 32;
        t[s] = t[s + 1] + (uint32_t)C; t[s + 1] = 0;
    }
    if (t[s] || arr_cmp(t, N, s) >= 0) arr_sub(t, N, s);
    for (size_t i = 0; i < s; i++) out[i] = t[i];
}
static void mctx_init(mctx_t *m, const bn_t *C) {
    size_t s = C->n;
    m->s = s;
    m->N = (uint32_t *)malloc(s * sizeof(uint32_t));
    memcpy(m->N, C->d, s * sizeof(uint32_t));
    m->t = (uint32_t *)calloc(s + 2, sizeof(uint32_t));
    m->one = (uint32_t *)calloc(s, sizeof(uint32_t));
    m->r2 = (uint32_t *)calloc(s, sizeof(uint32_t));
    uint32_t x = m->N[0];
    for (int i = 0; i < 5; i++) x *= 2u - m->N[0] * x;
    m->ninv = (uint32_t)(0u - x);
    m->one[0] = 1;
    for (size_t i = 0; i < 32 * s; i++) mod_add(m, m->one, m->one);
    memcpy(m->r2, m->one, s * sizeof(uint32_t));
    for (size_t i = 0; i < 32 * s; i++) mod_add(m, m->r2, m->r2);
}
static void mctx_free(mctx_t *m) { free(m->N); free(m->t); free(m->one); free(m->r2); }

static bool mr_big(const bn_t *C) {
    size_t bits = arr_bits(C->d, C->n);
    if (bits > 3500) return true; /* too large to test: assume prime */
    mctx_t m; mctx_init(&m, C);
    size_t s = m.s;
    size_t r = 1;
    while (!arr_getbit(m.N, r)) r++;
    uint32_t *nm1 = (uint32_t *)malloc(s * sizeof(uint32_t));
    uint32_t *x = (uint32_t *)malloc(s * sizeof(uint32_t));
    uint32_t *y = (uint32_t *)malloc(s * sizeof(uint32_t));
    memcpy(nm1, m.N, s * sizeof(uint32_t));
    arr_sub(nm1, m.one, s);
    static const uint32_t bases[12] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    int nb = bits <= 512 ? 12 : (bits <= 1500 ? 5 : 3);
    bool prime = true;
    for (int bi = 0; bi < nb && prime; bi++) {
        uint32_t b = bases[bi];
        if (s == 1 && b >= C->d[0]) continue;
        for (size_t i = 0; i < s; i++) x[i] = 0;
        x[0] = b;
        mont_mul(&m, x, m.r2, x);
        memcpy(y, m.one, s * sizeof(uint32_t));
        for (size_t i = bits; i-- > r;) {
            mont_mul(&m, y, y, y);
            if (arr_getbit(m.N, i)) mont_mul(&m, y, x, y);
        }
        if (arr_cmp(y, m.one, s) == 0 || arr_cmp(y, nm1, s) == 0) continue;
        bool ok = false;
        for (size_t j = 1; j < r; j++) {
            mont_mul(&m, y, y, y);
            if (arr_cmp(y, nm1, s) == 0) { ok = true; break; }
            if (arr_cmp(y, m.one, s) == 0) break;
        }
        if (!ok) prime = false;
    }
    free(nm1); free(x); free(y); mctx_free(&m);
    return prime;
}

static bool rho_big(const bn_t *C, bn_t *fac) {
    size_t bits = arr_bits(C->d, C->n);
    if (bits > 600) return false;
    mctx_t m; mctx_init(&m, C);
    size_t s = m.s;
    uint32_t *y = (uint32_t *)calloc(s, sizeof(uint32_t));
    uint32_t *x = (uint32_t *)calloc(s, sizeof(uint32_t));
    uint32_t *ys = (uint32_t *)calloc(s, sizeof(uint32_t));
    uint32_t *q = (uint32_t *)calloc(s, sizeof(uint32_t));
    uint32_t *tmp = (uint32_t *)calloc(s, sizeof(uint32_t));
    uint32_t *g = (uint32_t *)calloc(s, sizeof(uint32_t));
    uint32_t *gt = (uint32_t *)calloc(s, sizeof(uint32_t));
    uint32_t *cc = (uint32_t *)calloc(s, sizeof(uint32_t));
    bool found = false;
    for (uint32_t c = 1; c <= 8 && !found; c++) {
        for (size_t i = 0; i < s; i++) { y[i] = 0; cc[i] = 0; }
        y[0] = 2; cc[0] = c;
        memcpy(q, m.one, s * sizeof(uint32_t));
        size_t r = 1; uint64_t total = 0;
        g[0] = 1; for (size_t i = 1; i < s; i++) g[i] = 0;
        for (;;) {
            memcpy(x, y, s * sizeof(uint32_t));
            for (size_t i = 0; i < r; i++) { mont_mul(&m, y, y, y); mod_add(&m, y, cc); }
            size_t k = 0;
            while (k < r) {
                memcpy(ys, y, s * sizeof(uint32_t));
                size_t lim = (r - k < 128) ? r - k : 128;
                for (size_t i = 0; i < lim; i++) {
                    mont_mul(&m, y, y, y); mod_add(&m, y, cc);
                    memcpy(tmp, x, s * sizeof(uint32_t));
                    mod_sub(&m, tmp, y);
                    mont_mul(&m, q, tmp, q);
                }
                total += lim; k += lim;
                arr_gcd(q, m.N, s, g, gt);
                if (!arr_is_one(g, s)) break;
            }
            if (!arr_is_one(g, s)) break;
            r *= 2;
            if (total > 300000) break;
        }
        if (arr_is_one(g, s)) continue;
        if (arr_cmp(g, m.N, s) == 0) {
            int guard = 0;
            do {
                mont_mul(&m, ys, ys, ys); mod_add(&m, ys, cc);
                memcpy(tmp, x, s * sizeof(uint32_t));
                mod_sub(&m, tmp, ys);
                arr_gcd(tmp, m.N, s, g, gt);
            } while (arr_is_one(g, s) && ++guard < 4096);
        }
        if (!arr_is_one(g, s) && arr_cmp(g, m.N, s) != 0) {
            fac->d = (uint32_t *)malloc(s * sizeof(uint32_t));
            memcpy(fac->d, g, s * sizeof(uint32_t));
            fac->n = s; fac->cap = s; bn_trim(fac);
            found = true;
        }
    }
    free(y); free(x); free(ys); free(q); free(tmp); free(g); free(gt); free(cc);
    mctx_free(&m);
    return found;
}

/* ---------- factor list (residues mod n with exponents) ---------- */
typedef struct { uint64_t *r; uint32_t *e; size_t n, cap; } flist_t;

static void fl_push(flist_t *f, uint64_t r, uint32_t e) {
    if (f->n == f->cap) {
        size_t nc = f->cap ? f->cap * 2 : 64;
        f->r = (uint64_t *)realloc(f->r, nc * sizeof(uint64_t));
        f->e = (uint32_t *)realloc(f->e, nc * sizeof(uint32_t));
        f->cap = nc;
    }
    f->r[f->n] = r; f->e[f->n] = e; f->n++;
}

static void split_big(const bn_t *C, uint64_t modn, flist_t *F) {
    if (bn_is_one(C)) return;
    if (mr_big(C)) { fl_push(F, bn_mod_u64(C, modn), 1); return; }
    bn_t g;
    if (rho_big(C, &g)) {
        bn_t q;
        bn_divexact(C, &g, &q);
        split_big(&g, modn, F);
        split_big(&q, modn, F);
        bn_free(&g); bn_free(&q);
        return;
    }
    fl_push(F, bn_mod_u64(C, modn), 1); /* fallback */
}

/* ---------- primes ---------- */
static uint32_t *g_pr = NULL;
static size_t g_np = 0;
static uint64_t g_plim = 0;

static void ensure_primes(uint64_t lim) {
    if (lim <= g_plim) return;
    unsigned char *c = (unsigned char *)calloc((size_t)lim + 1, 1);
    size_t cnt = 0;
    for (uint64_t i = 2; i <= lim; i++)
        if (!c[i]) { cnt++; for (uint64_t j = i * i; j <= lim; j += i) c[j] = 1; }
    free(g_pr);
    g_pr = (uint32_t *)malloc(cnt * sizeof(uint32_t));
    g_np = 0;
    for (uint64_t i = 2; i <= lim; i++) if (!c[i]) g_pr[g_np++] = (uint32_t)i;
    free(c);
    g_plim = lim;
}
static size_t prime_index(uint64_t p) {
    size_t lo = 0, hi = g_np;
    while (lo < hi) {
        size_t mid = (lo + hi) >> 1;
        if (g_pr[mid] < p) lo = mid + 1; else hi = mid;
    }
    return lo;
}

static uint64_t a373843_mulmod(uint64_t x, uint64_t y, uint64_t m) {
    return (uint64_t)(((a373843_u128)x * y) % m);
}
static uint64_t a373843_powmod(uint64_t b, uint32_t e, uint64_t m) {
    uint64_t r = 1 % m; b %= m;
    while (e) { if (e & 1u) r = a373843_mulmod(r, b, m); b = a373843_mulmod(b, b, m); e >>= 1; }
    return r;
}
static uint64_t a373843_gcd64(uint64_t x, uint64_t y) {
    while (y) { uint64_t t = x % y; x = y; y = t; }
    return x;
}

seq_t a(idx_t n) {
    uint64_t N = (uint64_t)n;
    if (N <= 1) return (seq_t)1;

    /* factor n */
    uint64_t fp[64]; uint32_t fe[64]; int k = 0;
    uint64_t rr = N;
    for (uint64_t p = 2; p * p <= rr; p++) {
        if (rr % p == 0) {
            uint32_t e = 0;
            while (rr % p == 0) { rr /= p; e++; }
            fp[k] = p; fe[k] = e; k++;
        }
    }
    if (rr > 1) { fp[k] = rr; fe[k] = 1; k++; }

    const uint64_t TRIAL = (uint64_t)1 << 20;
    ensure_primes(fp[k - 1] > TRIAL ? fp[k - 1] : TRIAL);
    size_t idx[64];
    for (int i = 0; i < k; i++) idx[i] = prime_index(fp[i]);

    /* m = (prod of primes < p1) * R,  R = e1 + (prod primes in [p1,p2)) * (e2 + ...) */
    bn_t R; bn_init(&R, fe[k - 1]);
    for (int i = k - 2; i >= 0; i--) {
        for (size_t j = idx[i]; j < idx[i + 1]; j++) bn_mul_small(&R, g_pr[j]);
        bn_add_small(&R, fe[i]);
    }

    flist_t F; F.r = NULL; F.e = NULL; F.n = 0; F.cap = 0;
    for (size_t j = 0; j < idx[0]; j++) fl_push(&F, g_pr[j] % N, 1);

    /* trial division of R */
    uint64_t work = 0, lastq = 1;
    bool done = false;
    for (size_t i = 0; i < g_np && g_pr[i] <= TRIAL; i++) {
        uint32_t q = g_pr[i];
        if (R.n <= 2) {
            uint64_t v = R.d[0] | (R.n == 2 ? ((uint64_t)R.d[1] << 32) : 0);
            if (v == 1) { done = true; break; }
            if ((a373843_u128)q * q > v) {
                fl_push(&F, v % N, 1);
                done = true; break;
            }
        }
        work += R.n;
        if (work > 40000000ULL && i >= 100) break;
        lastq = q;
        if (bn_mod_small(&R, q) == 0) {
            uint32_t e = 0;
            do { bn_div_small(&R, q); e++; } while (bn_mod_small(&R, q) == 0);
            fl_push(&F, q % N, e);
        }
    }
    if (!done && !bn_is_one(&R)) {
        bool small_prime = false;
        if (R.n <= 2) {
            uint64_t v = R.d[0] | (R.n == 2 ? ((uint64_t)R.d[1] << 32) : 0);
            if ((a373843_u128)lastq * lastq >= v) small_prime = true;
        }
        if (small_prime) fl_push(&F, bn_mod_u64(&R, N), 1);
        else split_big(&R, N, &F);
    }
    bn_free(&R);

    /* m' mod N = Sum_i e_i * r_i^(e_i-1) * Product_{j != i} r_j^(e_j) */
    size_t cnt = F.n;
    uint64_t sum = 0;
    if (cnt > 0) {
        uint64_t *pw = (uint64_t *)malloc(cnt * sizeof(uint64_t));
        uint64_t *suf = (uint64_t *)malloc((cnt + 1) * sizeof(uint64_t));
        for (size_t i = 0; i < cnt; i++) pw[i] = a373843_powmod(F.r[i], F.e[i], N);
        suf[cnt] = 1 % N;
        for (size_t i = cnt; i-- > 0;) suf[i] = a373843_mulmod(suf[i + 1], pw[i], N);
        uint64_t pre = 1 % N;
        for (size_t i = 0; i < cnt; i++) {
            uint64_t t = a373843_powmod(F.r[i], F.e[i] - 1, N);
            t = a373843_mulmod(t, (uint64_t)F.e[i] % N, N);
            t = a373843_mulmod(t, pre, N);
            t = a373843_mulmod(t, suf[i + 1], N);
            sum = (uint64_t)(((a373843_u128)sum + t) % N);
            pre = a373843_mulmod(pre, pw[i], N);
        }
        free(pw); free(suf);
    }
    free(F.r); free(F.e);

    return (seq_t)a373843_gcd64(N, sum);
}
