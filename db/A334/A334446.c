/*
 * A334446  Decimal expansion of Product_{k>=1} (1 - 1/A002144(k)^4).
 * https://oeis.org/A334446
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, cons
 * Formula:   a(n) = n-th decimal digit of P = Product_{p prime, p==1 mod 4}
 *            (1 - 1/p^4), computed with P(s)^2 =
 *            P(2s)*lambda(2s)/(lambda(s)*beta(s)), where lambda(s) =
 *            Sum_{k>=0} 1/(2k+1)^s and beta(s) = Sum_{k>=0} (-1)^k/(2k+1)^s
 *            (Dirichlet beta). The recursion starts at P = 1 for large s and
 *            is solved down...
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 106 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct { uint32_t *d; int n; int cap; } A334446_bg;

#define A334446_B 1000000000ULL

static int A334446_F = 0;
static uint8_t *A334446_dig = 0;
static long A334446_ndig = 0;

static A334446_bg A334446_make(int cap) {
    A334446_bg r;
    if (cap < 1) cap = 1;
    r.d = (uint32_t *)calloc((size_t)cap, sizeof(uint32_t));
    r.n = 0;
    r.cap = cap;
    return r;
}
static void A334446_free(A334446_bg *a) {
    free(a->d);
    a->d = 0; a->n = 0; a->cap = 0;
}
static void A334446_trim(A334446_bg *a) {
    while (a->n > 0 && a->d[a->n - 1] == 0) a->n--;
}
static void A334446_reserve(A334446_bg *a, int c) {
    if (c > a->cap) {
        a->d = (uint32_t *)realloc(a->d, (size_t)c * sizeof(uint32_t));
        a->cap = c;
    }
}
static A334446_bg A334446_u64(uint64_t v) {
    A334446_bg r = A334446_make(4);
    while (v) { r.d[r.n++] = (uint32_t)(v % A334446_B); v /= A334446_B; }
    return r;
}
static A334446_bg A334446_copy(const A334446_bg *a) {
    A334446_bg r = A334446_make(a->n + 1);
    if (a->n) memcpy(r.d, a->d, (size_t)a->n * sizeof(uint32_t));
    r.n = a->n;
    return r;
}
static int A334446_cmp(const A334446_bg *a, const A334446_bg *b) {
    if (a->n != b->n) return a->n < b->n ? -1 : 1;
    for (int i = a->n - 1; i >= 0; i--)
        if (a->d[i] != b->d[i]) return a->d[i] < b->d[i] ? -1 : 1;
    return 0;
}
static A334446_bg A334446_add(const A334446_bg *a, const A334446_bg *b) {
    int m = a->n > b->n ? a->n : b->n;
    A334446_bg r = A334446_make(m + 1);
    uint64_t c = 0;
    for (int i = 0; i < m; i++) {
        uint64_t x = c + (i < a->n ? a->d[i] : 0) + (i < b->n ? b->d[i] : 0);
        r.d[i] = (uint32_t)(x % A334446_B);
        c = x / A334446_B;
    }
    r.n = m;
    if (c) r.d[r.n++] = (uint32_t)c;
    A334446_trim(&r);
    return r;
}
static void A334446_addto(A334446_bg *a, const A334446_bg *b) {
    int m = a->n > b->n ? a->n : b->n;
    A334446_reserve(a, m + 1);
    uint64_t c = 0;
    for (int i = 0; i < m; i++) {
        uint64_t x = c + (i < a->n ? a->d[i] : 0) + (i < b->n ? b->d[i] : 0);
        a->d[i] = (uint32_t)(x % A334446_B);
        c = x / A334446_B;
    }
    a->n = m;
    if (c) a->d[a->n++] = (uint32_t)c;
    A334446_trim(a);
}
/* requires a >= b */
static A334446_bg A334446_sub(const A334446_bg *a, const A334446_bg *b) {
    A334446_bg r = A334446_make(a->n + 1);
    int64_t br = 0;
    for (int i = 0; i < a->n; i++) {
        int64_t t = (int64_t)a->d[i] - (i < b->n ? (int64_t)b->d[i] : 0) - br;
        if (t < 0) { t += (int64_t)A334446_B; br = 1; } else br = 0;
        r.d[i] = (uint32_t)t;
    }
    r.n = a->n;
    A334446_trim(&r);
    return r;
}
static void A334446_mulsmall(A334446_bg *a, uint64_t m) {
    A334446_reserve(a, a->n + 3);
    uint64_t c = 0;
    for (int i = 0; i < a->n; i++) {
        uint64_t x = (uint64_t)a->d[i] * m + c;
        a->d[i] = (uint32_t)(x % A334446_B);
        c = x / A334446_B;
    }
    while (c) { a->d[a->n++] = (uint32_t)(c % A334446_B); c /= A334446_B; }
    A334446_trim(a);
}
static uint64_t A334446_divsmall(A334446_bg *a, uint64_t m) {
    uint64_t r = 0;
    for (int i = a->n - 1; i >= 0; i--) {
        uint64_t x = r * A334446_B + a->d[i];
        a->d[i] = (uint32_t)(x / m);
        r = x % m;
    }
    A334446_trim(a);
    return r;
}
static A334446_bg A334446_mul(const A334446_bg *a, const A334446_bg *b) {
    if (a->n == 0 || b->n == 0) return A334446_make(1);
    A334446_bg r = A334446_make(a->n + b->n);
    for (int i = 0; i < a->n; i++) {
        uint64_t c = 0;
        uint64_t ai = a->d[i];
        for (int j = 0; j < b->n; j++) {
            uint64_t cur = (uint64_t)r.d[i + j] + ai * b->d[j] + c;
            r.d[i + j] = (uint32_t)(cur % A334446_B);
            c = cur / A334446_B;
        }
        r.d[i + b->n] = (uint32_t)c;
    }
    r.n = a->n + b->n;
    A334446_trim(&r);
    return r;
}
static A334446_bg A334446_shl(const A334446_bg *a, int k) {
    if (a->n == 0) return A334446_make(1);
    A334446_bg r = A334446_make(a->n + k);
    memcpy(r.d + k, a->d, (size_t)a->n * sizeof(uint32_t));
    r.n = a->n + k;
    return r;
}
static A334446_bg A334446_shr(const A334446_bg *a, int k) {
    if (k >= a->n) return A334446_make(1);
    A334446_bg r = A334446_make(a->n - k);
    memcpy(r.d, a->d + k, (size_t)(a->n - k) * sizeof(uint32_t));
    r.n = a->n - k;
    A334446_trim(&r);
    return r;
}
/* floor(a / b), b nonzero */
static A334446_bg A334446_div(const A334446_bg *a, const A334446_bg *b) {
    if (a->n < b->n || A334446_cmp(a, b) < 0) return A334446_make(1);
    if (b->n == 1) {
        A334446_bg q = A334446_copy(a);
        A334446_divsmall(&q, b->d[0]);
        return q;
    }
    int n = b->n, m = a->n - n;
    uint64_t f = A334446_B / ((uint64_t)b->d[n - 1] + 1ULL);
    uint32_t *u = (uint32_t *)malloc((size_t)(a->n + 1) * sizeof(uint32_t));
    uint32_t *v = (uint32_t *)malloc((size_t)n * sizeof(uint32_t));
    uint64_t c = 0;
    for (int i = 0; i < a->n; i++) {
        uint64_t x = (uint64_t)a->d[i] * f + c;
        u[i] = (uint32_t)(x % A334446_B);
        c = x / A334446_B;
    }
    u[a->n] = (uint32_t)c;
    c = 0;
    for (int i = 0; i < n; i++) {
        uint64_t x = (uint64_t)b->d[i] * f + c;
        v[i] = (uint32_t)(x % A334446_B);
        c = x / A334446_B;
    }
    A334446_bg q = A334446_make(m + 1);
    for (int j = m; j >= 0; j--) {
        uint64_t num = (uint64_t)u[j + n] * A334446_B + u[j + n - 1];
        uint64_t qh = num / v[n - 1], rh = num % v[n - 1];
        while (qh >= A334446_B || qh * v[n - 2] > rh * A334446_B + u[j + n - 2]) {
            qh--;
            rh += v[n - 1];
            if (rh >= A334446_B) break;
        }
        int64_t borrow = 0;
        uint64_t carry = 0;
        for (int i = 0; i < n; i++) {
            uint64_t p = qh * v[i] + carry;
            carry = p / A334446_B;
            int64_t t = (int64_t)u[i + j] - (int64_t)(p % A334446_B) - borrow;
            if (t < 0) { t += (int64_t)A334446_B; borrow = 1; } else borrow = 0;
            u[i + j] = (uint32_t)t;
        }
        int64_t t = (int64_t)u[j + n] - (int64_t)carry - borrow;
        if (t < 0) { t += (int64_t)A334446_B; borrow = 1; } else borrow = 0;
        u[j + n] = (uint32_t)t;
        if (borrow) {
            qh--;
            carry = 0;
            for (int i = 0; i < n; i++) {
                uint64_t cur = (uint64_t)u[i + j] + v[i] + carry;
                u[i + j] = (uint32_t)(cur % A334446_B);
                carry = cur / A334446_B;
            }
            u[j + n] = (uint32_t)(((uint64_t)u[j + n] + carry) % A334446_B);
        }
        q.d[j] = (uint32_t)qh;
    }
    q.n = m + 1;
    A334446_trim(&q);
    free(u);
    free(v);
    return q;
}

/* fixed point: value = integer / 1e9^F */
static A334446_bg A334446_one(void) {
    A334446_bg o = A334446_u64(1);
    A334446_bg r = A334446_shl(&o, A334446_F);
    A334446_free(&o);
    return r;
}
static A334446_bg A334446_fmul(const A334446_bg *a, const A334446_bg *b) {
    A334446_bg p = A334446_mul(a, b);
    A334446_bg r = A334446_shr(&p, A334446_F);
    A334446_free(&p);
    return r;
}
static A334446_bg A334446_fdiv(const A334446_bg *a, const A334446_bg *b) {
    A334446_bg s = A334446_shl(a, A334446_F);
    A334446_bg q = A334446_div(&s, b);
    A334446_free(&s);
    return q;
}
static A334446_bg A334446_fsqrt(const A334446_bg *x) {
    A334446_bg X = A334446_shl(x, A334446_F);
    A334446_bg y = A334446_one();
    for (int it = 0; it < 400; it++) {
        A334446_bg q = A334446_div(&X, &y);
        A334446_bg t = A334446_add(&y, &q);
        A334446_free(&q);
        A334446_divsmall(&t, 2);
        if (A334446_cmp(&t, &y) >= 0) { A334446_free(&t); break; }
        A334446_free(&y);
        y = t;
    }
    A334446_free(&X);
    return y;
}
/* fixed-point 1/m^s */
static A334446_bg A334446_invpow(uint64_t m, int s) {
    A334446_bg base = A334446_one();
    A334446_divsmall(&base, m);
    A334446_bg res = A334446_one();
    int e = s;
    while (e) {
        if (e & 1) {
            A334446_bg t = A334446_fmul(&res, &base);
            A334446_free(&res);
            res = t;
        }
        e >>= 1;
        if (e) {
            if (base.n == 0) { A334446_free(&res); res = A334446_make(1); break; }
            A334446_bg t = A334446_fmul(&base, &base);
            A334446_free(&base);
            base = t;
        }
    }
    A334446_free(&base);
    return res;
}
/* Cohen-Villegas-Zagier: sum_{k>=0} (-1)^k inv[step*k+1], n terms */
static A334446_bg A334446_cvz(A334446_bg *inv, int n, int step) {
    A334446_bg t0 = A334446_u64(1), t1 = A334446_u64(3);
    for (int i = 2; i <= n; i++) {
        A334446_bg tmp = A334446_copy(&t1);
        A334446_mulsmall(&tmp, 6);
        A334446_bg t2 = A334446_sub(&tmp, &t0);
        A334446_free(&tmp);
        A334446_free(&t0);
        t0 = t1;
        t1 = t2;
    }
    A334446_bg d = t1;
    A334446_free(&t0);
    A334446_bg one1 = A334446_u64(1);
    A334446_bg mm = A334446_sub(&d, &one1);
    A334446_free(&one1);
    A334446_bg be = A334446_u64(1);
    A334446_bg Ae = A334446_make(4), Ao = A334446_make(4);
    for (int k = 0; k < n; k++) {
        int idx = step * k + 1;
        if (inv[idx].n == 0) break;
        A334446_bg pr = A334446_mul(&mm, &inv[idx]);
        if (k & 1) A334446_addto(&Ao, &pr); else A334446_addto(&Ae, &pr);
        A334446_free(&pr);
        if (k == n - 1) break;
        A334446_mulsmall(&be, 2ULL * (uint64_t)(n + k));
        A334446_mulsmall(&be, (uint64_t)(n - k));
        A334446_divsmall(&be, (uint64_t)(2 * k + 1) * (uint64_t)(k + 1));
        A334446_bg nm = A334446_sub(&mm, &be);
        A334446_free(&mm);
        mm = nm;
    }
    A334446_bg res;
    if (A334446_cmp(&Ae, &Ao) < 0) {
        res = A334446_make(1);
    } else {
        A334446_bg diff = A334446_sub(&Ae, &Ao);
        res = A334446_div(&diff, &d);
        A334446_free(&diff);
    }
    A334446_free(&Ae); A334446_free(&Ao); A334446_free(&mm);
    A334446_free(&be); A334446_free(&d);
    return res;
}

/* lambda(s) = sum over odd m of m^-s ; beta(s) = Dirichlet beta (if needbeta) */
static void A334446_series(int s, A334446_bg *lam, A334446_bg *bet, bool needbeta) {
    int F = A334446_F;
    int ncvz = (int)(9.0 * F * 1.3066) + 6;
    int M = 2 * ncvz + 2;
    A334446_bg *inv = (A334446_bg *)calloc((size_t)(M + 1), sizeof(A334446_bg));
    int *spf = (int *)calloc((size_t)(M + 1), sizeof(int));
    for (int i = 2; i <= M; i++) {
        if (spf[i] == 0) {
            for (int j = i; j <= M; j += i) if (spf[j] == 0) spf[j] = i;
        }
    }
    inv[0] = A334446_make(1);
    inv[1] = A334446_one();
    bool dead = false;
    for (int m = 2; m <= M; m++) {
        if (dead) { inv[m] = A334446_make(1); continue; }
        if (spf[m] == m) {
            inv[m] = A334446_invpow((uint64_t)m, s);
        } else {
            inv[m] = A334446_fmul(&inv[spf[m]], &inv[m / spf[m]]);
        }
        if (inv[m].n == 0) dead = true;
    }
    A334446_bg eta = A334446_cvz(inv, ncvz, 1);
    if (needbeta) *bet = A334446_cvz(inv, ncvz, 2);
    else *bet = A334446_make(1);
    for (int m = 0; m <= M; m++) A334446_free(&inv[m]);
    free(inv);
    free(spf);
    /* lambda = eta * (1 - 2^-s) / (1 - 2^(1-s)) */
    A334446_bg pw = A334446_one();
    int e = s;
    while (e >= 29 && pw.n > 0) { A334446_divsmall(&pw, 1ULL << 29); e -= 29; }
    if (pw.n > 0 && e > 0) A334446_divsmall(&pw, 1ULL << e);
    A334446_bg pw2 = A334446_copy(&pw);
    A334446_mulsmall(&pw2, 2);
    A334446_bg o = A334446_one();
    A334446_bg t1 = A334446_sub(&o, &pw);
    A334446_bg t2 = A334446_sub(&o, &pw2);
    A334446_bg num = A334446_fmul(&eta, &t1);
    *lam = A334446_fdiv(&num, &t2);
    A334446_free(&num); A334446_free(&t1); A334446_free(&t2);
    A334446_free(&o); A334446_free(&pw); A334446_free(&pw2); A334446_free(&eta);
}

static void A334446_compute(long D) {
    int F = (int)((D + 40) / 9 + 2);
    A334446_F = F;
    int K = 0;
    while ((4.0 * (double)(1 << K)) * 0.69897 < 9.0 * F + 5.0) K++;
    A334446_bg P = A334446_make(1), prevLam = A334446_make(1);
    for (int j = K; j >= 0; j--) {
        int s = 4 << j;
        A334446_bg lam, bet;
        A334446_series(s, &lam, &bet, j < K);
        if (j == K) {
            A334446_free(&P);
            P = A334446_one();
            A334446_free(&prevLam);
            prevLam = lam;
            A334446_free(&bet);
        } else {
            A334446_bg a1 = A334446_fmul(&P, &prevLam);
            A334446_bg a2 = A334446_fmul(&lam, &bet);
            A334446_bg x = A334446_fdiv(&a1, &a2);
            A334446_free(&a1); A334446_free(&a2);
            A334446_free(&P); A334446_free(&bet); A334446_free(&prevLam);
            P = A334446_fsqrt(&x);
            A334446_free(&x);
            prevLam = lam;
        }
    }
    long nd = 9L * F - 30;
    free(A334446_dig);
    A334446_dig = (uint8_t *)malloc((size_t)nd);
    for (long i = 0; i < nd; i++) {
        long q = i / 9;
        int r = (int)(i % 9);
        long idx = F - 1 - q;
        uint32_t limb = (idx >= 0 && idx < P.n) ? P.d[idx] : 0;
        uint32_t p10 = 1;
        for (int t = 0; t < 8 - r; t++) p10 *= 10;
        A334446_dig[i] = (uint8_t)((limb / p10) % 10);
    }
    A334446_ndig = nd;
    A334446_free(&P);
    A334446_free(&prevLam);
}

seq_t a(idx_t n) {
    if ((long)n >= A334446_ndig) {
        long D = 2 * (long)n + 2;
        if (D < 150) D = 150;
        A334446_compute(D);
    }
    return (seq_t)A334446_dig[(long)n];
}
