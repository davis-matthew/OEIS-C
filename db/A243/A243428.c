/*
 * A243428  Semiprimes A001358(n) such that A001358(n) + 2^n is also a
 *          semiprime.
 * https://oeis.org/A243428
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, less
 * Formula:   search: a(n) = n-th semiprime s_k = A001358(k) (k = 1, 2, ...)
 *            such that s_k + 2^k is also a semiprime; the large numbers s_k +
 *            2^k use fixed-width multi-precision arithmetic (trial division,
 *            Miller-Rabin, Pollard-Brent rho)
 * Range:     u8 n <= 12, u16 n <= 22, u32 n <= 22, u64 n <= 22, u128 n <= 22,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 22 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#define A43_ML 8
typedef uint64_t a43_u64;
typedef unsigned __int128 a43_u128;
typedef struct { a43_u64 d[A43_ML]; } a43_big;

static void a43_zero(a43_big *x) { memset(x, 0, sizeof *x); }
static void a43_set(a43_big *x, a43_u64 v) { a43_zero(x); x->d[0] = v; }
static int a43_cmp(const a43_big *a, const a43_big *b) {
    for (int i = A43_ML - 1; i >= 0; i--)
        if (a->d[i] != b->d[i]) return a->d[i] < b->d[i] ? -1 : 1;
    return 0;
}
static void a43_sub(a43_big *a, const a43_big *b) {
    a43_u64 br = 0;
    for (int i = 0; i < A43_ML; i++) {
        a43_u64 ai = a->d[i], bi = b->d[i];
        a43_u64 t = ai - bi;
        a43_u64 nb = (ai < bi) | (t < br);
        a->d[i] = t - br;
        br = nb;
    }
}
static bool a43_iszero(const a43_big *x) {
    for (int i = 0; i < A43_ML; i++) if (x->d[i]) return false;
    return true;
}
static bool a43_isone(const a43_big *x) {
    if (x->d[0] != 1) return false;
    for (int i = 1; i < A43_ML; i++) if (x->d[i]) return false;
    return true;
}
static int a43_nl(const a43_big *x) {
    for (int i = A43_ML - 1; i >= 0; i--) if (x->d[i]) return i + 1;
    return 0;
}
static void a43_shr1(a43_big *x) {
    for (int i = 0; i < A43_ML - 1; i++) x->d[i] = (x->d[i] >> 1) | (x->d[i + 1] << 63);
    x->d[A43_ML - 1] >>= 1;
}
static void a43_shl1(a43_big *x) {
    for (int i = A43_ML - 1; i > 0; i--) x->d[i] = (x->d[i] << 1) | (x->d[i - 1] >> 63);
    x->d[0] <<= 1;
}
static bool a43_lt_u64(const a43_big *x, a43_u64 v) {
    for (int i = 1; i < A43_ML; i++) if (x->d[i]) return false;
    return x->d[0] < v;
}
static a43_u64 a43_mod32(const a43_big *x, a43_u64 p) {
    a43_u64 rem = 0;
    for (int i = a43_nl(x) - 1; i >= 0; i--) {
        rem = ((rem << 32) | (x->d[i] >> 32)) % p;
        rem = ((rem << 32) | (x->d[i] & 0xffffffffULL)) % p;
    }
    return rem;
}
static void a43_div32(a43_big *x, a43_u64 p) {
    a43_u64 rem = 0;
    for (int i = A43_ML - 1; i >= 0; i--) {
        a43_u64 hi = (rem << 32) | (x->d[i] >> 32);
        a43_u64 qh = hi / p; rem = hi % p;
        a43_u64 lo = (rem << 32) | (x->d[i] & 0xffffffffULL);
        a43_u64 ql = lo / p; rem = lo % p;
        x->d[i] = (qh << 32) | ql;
    }
}
static void a43_gcd(a43_big *r, const a43_big *a0, const a43_big *b0) {
    a43_big a = *a0, b = *b0;
    if (a43_iszero(&a)) { *r = b; return; }
    if (a43_iszero(&b)) { *r = a; return; }
    int sh = 0;
    while (!(a.d[0] & 1) && !(b.d[0] & 1)) { a43_shr1(&a); a43_shr1(&b); sh++; }
    while (!(a.d[0] & 1)) a43_shr1(&a);
    for (;;) {
        while (!(b.d[0] & 1)) a43_shr1(&b);
        if (a43_cmp(&a, &b) > 0) { a43_big t = a; a = b; b = t; }
        a43_sub(&b, &a);
        if (a43_iszero(&b)) break;
    }
    while (sh-- > 0) a43_shl1(&a);
    *r = a;
}
static void a43_divmod(a43_big *q, const a43_big *a, const a43_big *b) {
    a43_big rr;
    a43_zero(q); a43_zero(&rr);
    for (int i = 64 * A43_ML - 1; i >= 0; i--) {
        a43_shl1(&rr);
        rr.d[0] |= (a->d[i / 64] >> (i % 64)) & 1;
        if (a43_cmp(&rr, b) >= 0) {
            a43_sub(&rr, b);
            q->d[i / 64] |= (a43_u64)1 << (i % 64);
        }
    }
}

/* Montgomery context */
static a43_big a43_n, a43_r1, a43_r2;
static int a43_l;
static a43_u64 a43_minv;

static void a43_mont_setup(const a43_big *m) {
    a43_n = *m;
    a43_l = a43_nl(m);
    a43_u64 n0 = m->d[0], x = n0;
    for (int i = 0; i < 6; i++) x *= 2 - n0 * x;
    a43_minv = (a43_u64)0 - x;
    a43_big t;
    a43_set(&t, 1);
    for (int i = 0; i < 64 * a43_l; i++) { a43_shl1(&t); if (a43_cmp(&t, m) >= 0) a43_sub(&t, m); }
    a43_r1 = t;
    for (int i = 0; i < 64 * a43_l; i++) { a43_shl1(&t); if (a43_cmp(&t, m) >= 0) a43_sub(&t, m); }
    a43_r2 = t;
}
static void a43_montmul(a43_big *r, const a43_big *a, const a43_big *b) {
    int l = a43_l;
    a43_u64 t[A43_ML + 2];
    memset(t, 0, sizeof t);
    for (int i = 0; i < l; i++) {
        a43_u128 C = 0, s;
        for (int j = 0; j < l; j++) {
            s = (a43_u128)a->d[j] * b->d[i] + t[j] + C;
            t[j] = (a43_u64)s; C = s >> 64;
        }
        s = (a43_u128)t[l] + C;
        t[l] = (a43_u64)s; t[l + 1] = (a43_u64)(s >> 64);
        a43_u64 mm = t[0] * a43_minv;
        s = (a43_u128)mm * a43_n.d[0] + t[0];
        C = s >> 64;
        for (int j = 1; j < l; j++) {
            s = (a43_u128)mm * a43_n.d[j] + t[j] + C;
            t[j - 1] = (a43_u64)s; C = s >> 64;
        }
        s = (a43_u128)t[l] + C;
        t[l - 1] = (a43_u64)s;
        t[l] = t[l + 1] + (a43_u64)(s >> 64);
    }
    a43_big res;
    a43_zero(&res);
    for (int i = 0; i <= l; i++) res.d[i] = t[i];
    if (a43_cmp(&res, &a43_n) >= 0) a43_sub(&res, &a43_n);
    *r = res;
}
static void a43_addmod(a43_big *r, const a43_big *a, const a43_big *b) {
    a43_big t;
    a43_zero(&t);
    a43_u128 c = 0;
    for (int i = 0; i < a43_l; i++) {
        a43_u128 s = (a43_u128)a->d[i] + b->d[i] + c;
        t.d[i] = (a43_u64)s; c = s >> 64;
    }
    t.d[a43_l] = (a43_u64)c;
    if (a43_cmp(&t, &a43_n) >= 0) a43_sub(&t, &a43_n);
    *r = t;
}
static void a43_absdiff(a43_big *r, const a43_big *a, const a43_big *b) {
    if (a43_cmp(a, b) >= 0) { *r = *a; a43_sub(r, b); }
    else { *r = *b; a43_sub(r, a); }
}
static void a43_powmod(a43_big *r, const a43_big *base, const a43_big *e) {
    a43_big res = a43_r1;
    int top = a43_nl(e);
    for (int i = 64 * top - 1; i >= 0; i--) {
        a43_montmul(&res, &res, &res);
        if ((e->d[i / 64] >> (i % 64)) & 1) a43_montmul(&res, &res, base);
    }
    *r = res;
}

/* Miller-Rabin; m odd and > 37 */
static bool a43_mr(const a43_big *m) {
    static const a43_u64 bases[12] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    a43_mont_setup(m);
    a43_big d = *m;
    d.d[0] -= 1;
    int s = 0;
    while (!(d.d[0] & 1)) { a43_shr1(&d); s++; }
    a43_big minus1 = *m;
    a43_sub(&minus1, &a43_r1);
    for (int b = 0; b < 12; b++) {
        a43_big a, x;
        a43_set(&a, bases[b]);
        a43_montmul(&a, &a, &a43_r2);
        a43_powmod(&x, &a, &d);
        if (a43_cmp(&x, &a43_r1) == 0 || a43_cmp(&x, &minus1) == 0) continue;
        bool ok = false;
        for (int j = 1; j < s; j++) {
            a43_montmul(&x, &x, &x);
            if (a43_cmp(&x, &minus1) == 0) { ok = true; break; }
        }
        if (!ok) return false;
    }
    return true;
}

/* small primes for trial division */
#define A43_SIEVE 65536
static a43_u64 a43_pr[7000];
static unsigned a43_np = 0;
static a43_u64 a43_pmax, a43_P2, a43_P3;

static void a43_init_primes(void) {
    if (a43_np) return;
    static unsigned char comp[A43_SIEVE];
    memset(comp, 0, sizeof comp);
    for (unsigned i = 2; i < A43_SIEVE; i++) {
        if (comp[i]) continue;
        a43_pr[a43_np++] = i;
        for (unsigned j = i * i; j < A43_SIEVE; j += i) comp[j] = 1;
    }
    a43_pmax = a43_pr[a43_np - 1];
    a43_P2 = a43_pmax * a43_pmax;
    a43_P3 = a43_P2 * a43_pmax;
}

/* x > 1 with no prime factor <= pmax */
static bool a43_rough_prime(const a43_big *x) {
    if (a43_lt_u64(x, a43_P2)) return true;
    return a43_mr(x);
}

static void a43_f(a43_big *y, const a43_big *c) {
    a43_montmul(y, y, y);
    a43_addmod(y, y, c);
}

/* Pollard-Brent rho: finds a nontrivial factor of odd composite m, or gives up */
static bool a43_rho(const a43_big *m, a43_big *g) {
    a43_mont_setup(m);
    for (a43_u64 c = 1; c <= 4; c++) {
        a43_big cc, y, x, ys, q, diff;
        a43_set(&cc, c);
        a43_set(&y, 2);
        q = a43_r1;
        a43_set(g, 1);
        a43_u64 r = 1, it = 0;
        bool gaveup = false;
        for (;;) {
            x = y;
            for (a43_u64 i = 0; i < r; i++) a43_f(&y, &cc);
            it += r;
            a43_u64 k = 0;
            do {
                ys = y;
                a43_u64 lim = (r - k < 512) ? r - k : 512;
                for (a43_u64 i = 0; i < lim; i++) {
                    a43_f(&y, &cc);
                    a43_absdiff(&diff, &x, &y);
                    a43_montmul(&q, &q, &diff);
                }
                a43_gcd(g, &q, m);
                k += lim;
                it += lim;
            } while (k < r && a43_isone(g));
            if (!a43_isone(g)) break;
            r *= 2;
            if (it > ((a43_u64)1 << 22)) { gaveup = true; break; }
        }
        if (gaveup) return false;
        if (a43_cmp(g, m) == 0) {
            int guard = 0;
            do {
                a43_f(&ys, &cc);
                a43_absdiff(&diff, &x, &ys);
                a43_gcd(g, &diff, m);
                guard++;
            } while (a43_isone(g) && guard < 4096);
        }
        if (!a43_isone(g) && a43_cmp(g, m) != 0) return true;
    }
    return false;
}

static bool a43_is_semiprime(a43_big N) {
    int c = 0;
    bool broke = false;
    for (unsigned i = 0; i < a43_np; i++) {
        a43_u64 p = a43_pr[i];
        if (a43_lt_u64(&N, p * p)) { broke = true; break; }
        while (a43_mod32(&N, p) == 0) {
            a43_div32(&N, p);
            c++;
            if (c > 2) return false;
        }
    }
    if (a43_isone(&N)) return c == 2;
    if (broke) return c + 1 == 2;
    if (c >= 2) return false;
    if (a43_rough_prime(&N)) return c + 1 == 2;
    if (c >= 1) return false;
    if (a43_lt_u64(&N, a43_P3)) return true;  /* composite, no factor <= pmax, < pmax^3 */
    a43_big g, h;
    if (!a43_rho(&N, &g)) return true;       /* no factor found: both factors are large */
    a43_divmod(&h, &N, &g);
    return a43_rough_prime(&g) && a43_rough_prime(&h);
}

static int a43_omega_small(a43_u64 x) {
    int cnt = 0;
    while (x % 2 == 0) { x /= 2; if (++cnt > 2) return cnt; }
    for (a43_u64 d = 3; d * d <= x; d += 2)
        while (x % d == 0) { x /= d; if (++cnt > 2) return cnt; }
    if (x > 1) cnt++;
    return cnt;
}

#define A43_MAXK 440
static a43_u64 a43_terms[A43_MAXK + 8];
static idx_t a43_nterms = 0;
static a43_u64 a43_cand = 3;
static unsigned a43_k = 0;

seq_t a(idx_t n) {
    if (n == 0) return 0;
    a43_init_primes();
    while (a43_nterms < n) {
        if (a43_k >= A43_MAXK) return 0;
        do { a43_cand++; } while (a43_omega_small(a43_cand) != 2);
        a43_k++;
        a43_big N;
        a43_zero(&N);
        N.d[a43_k / 64] |= (a43_u64)1 << (a43_k % 64);
        a43_u128 s = (a43_u128)N.d[0] + a43_cand;
        N.d[0] = (a43_u64)s;
        for (int i = 1; i < A43_ML && (s >> 64); i++) {
            s = (a43_u128)N.d[i] + 1;
            N.d[i] = (a43_u64)s;
        }
        if (a43_is_semiprime(N)) a43_terms[a43_nterms++] = a43_cand;
    }
    return (seq_t)a43_terms[n - 1];
}
