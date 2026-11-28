/*
 * A154220  a(n) is the integer remainder of A001163(n) divided by 10.
 * https://oeis.org/A154220
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, easy, less
 * Formula:   a(n) = numerator of g(n) in lowest terms, taken mod 10 (sign
 *            kept, C-style remainder), where sum g(k) x^k = exp( sum_{j>=1}
 *            B_{2j}/(2j(2j-1)) x^(2j-1) ) is the Stirling series
 *            (A001163/A001164): g(0)=1, g(n) = (1/n) * sum_{k odd, k<=n}
 *            B_{k+1}/(k+1) * g(n-k). Exact rationals via own bignum
 * Range:     i8 n <= 74, i16 n <= 74, i32 n <= 74, i64 n <= 74, i128 n <= 74,
 *            big any n
 * Validated: partial, pass, 75 terms through n = 74 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#define A154_LIM 128
#define A154_NP 100
#define A154_MAXN 120

typedef struct { int neg; int len; uint32_t d[A154_LIM]; } A154Big;
typedef struct { A154Big num; unsigned char e[A154_NP]; } A154R;

static uint32_t a154_pr[A154_NP];
static bool a154_pinit = false;

static void a154_init_primes(void) {
    int c = 0;
    uint32_t x = 2;
    if (a154_pinit) return;
    while (c < A154_NP) {
        bool ok = true;
        uint32_t q;
        for (q = 2; q * q <= x; q++) if (x % q == 0) { ok = false; break; }
        if (ok) a154_pr[c++] = x;
        x++;
    }
    a154_pinit = true;
}

static void b_trim(A154Big *a) {
    while (a->len > 0 && a->d[a->len - 1] == 0) a->len--;
    if (a->len == 0) a->neg = 0;
}
static void b_set_small(A154Big *a, uint32_t v) {
    a->neg = 0; a->len = 0;
    if (v) { a->d[0] = v; a->len = 1; }
}
static void b_mul_small(A154Big *a, uint32_t m) {
    uint64_t carry = 0;
    int i;
    if (m == 0) { a->len = 0; a->neg = 0; return; }
    for (i = 0; i < a->len; i++) {
        uint64_t cur = (uint64_t)a->d[i] * m + carry;
        a->d[i] = (uint32_t)cur;
        carry = cur >> 32;
    }
    if (carry && a->len < A154_LIM) a->d[a->len++] = (uint32_t)carry;
}
static uint32_t b_mod_small(const A154Big *a, uint32_t m) {
    uint64_t rem = 0;
    int i;
    for (i = a->len - 1; i >= 0; i--) rem = (((rem << 32) | a->d[i]) % m);
    return (uint32_t)rem;
}
static void b_div_small(A154Big *a, uint32_t m) {
    uint64_t rem = 0;
    int i;
    for (i = a->len - 1; i >= 0; i--) {
        uint64_t cur = (rem << 32) | a->d[i];
        a->d[i] = (uint32_t)(cur / m);
        rem = cur % m;
    }
    b_trim(a);
}
static int b_cmp_mag(const A154Big *a, const A154Big *b) {
    int i;
    if (a->len != b->len) return a->len < b->len ? -1 : 1;
    for (i = a->len - 1; i >= 0; i--)
        if (a->d[i] != b->d[i]) return a->d[i] < b->d[i] ? -1 : 1;
    return 0;
}
static void b_add_mag(A154Big *a, const A154Big *b) {
    uint64_t carry = 0;
    int i, n = a->len > b->len ? a->len : b->len;
    for (i = 0; i < n; i++) {
        uint64_t cur = carry;
        if (i < a->len) cur += a->d[i];
        if (i < b->len) cur += b->d[i];
        a->d[i] = (uint32_t)cur;
        carry = cur >> 32;
    }
    a->len = n;
    if (carry && a->len < A154_LIM) a->d[a->len++] = (uint32_t)carry;
}
static void b_sub_mag(A154Big *a, const A154Big *b) { /* |a| >= |b| */
    int64_t borrow = 0;
    int i;
    for (i = 0; i < a->len; i++) {
        int64_t cur = (int64_t)a->d[i] - borrow - (i < b->len ? (int64_t)b->d[i] : 0);
        if (cur < 0) { cur += ((int64_t)1 << 32); borrow = 1; } else borrow = 0;
        a->d[i] = (uint32_t)cur;
    }
    b_trim(a);
}
static void b_add(A154Big *a, const A154Big *b) {
    if (b->len == 0) return;
    if (a->len == 0) { *a = *b; return; }
    if (a->neg == b->neg) { b_add_mag(a, b); return; }
    if (b_cmp_mag(a, b) >= 0) b_sub_mag(a, b);
    else { A154Big t = *b; b_sub_mag(&t, a); *a = t; }
}
static void b_mul(A154Big *r, const A154Big *a, const A154Big *b) {
    int i, j, n;
    if (a->len == 0 || b->len == 0) { r->len = 0; r->neg = 0; return; }
    n = a->len + b->len;
    if (n > A154_LIM) n = A154_LIM;
    for (i = 0; i < n; i++) r->d[i] = 0;
    for (i = 0; i < a->len; i++) {
        uint64_t carry = 0;
        for (j = 0; j < b->len && i + j < n; j++) {
            uint64_t cur = (uint64_t)a->d[i] * b->d[j] + r->d[i + j] + carry;
            r->d[i + j] = (uint32_t)cur;
            carry = cur >> 32;
        }
        if (i + j < n) r->d[i + j] = (uint32_t)carry;
    }
    r->len = n;
    r->neg = a->neg ^ b->neg;
    b_trim(r);
}

static void r_norm(A154R *x) {
    int i;
    if (x->num.len == 0) { memset(x->e, 0, sizeof(x->e)); x->num.neg = 0; return; }
    for (i = 0; i < A154_NP; i++) {
        while (x->e[i] > 0 && b_mod_small(&x->num, a154_pr[i]) == 0) {
            b_div_small(&x->num, a154_pr[i]);
            x->e[i]--;
        }
    }
}
static void r_set_small(A154R *x, uint32_t v) {
    memset(x->e, 0, sizeof(x->e));
    b_set_small(&x->num, v);
}
static void r_mul_small(A154R *x, int m) {
    if (m < 0) { m = -m; if (x->num.len) x->num.neg ^= 1; }
    b_mul_small(&x->num, (uint32_t)m);
    r_norm(x);
}
static void r_div_small(A154R *x, int m) {
    int i;
    for (i = 0; i < A154_NP && m > 1; i++)
        while (m % (int)a154_pr[i] == 0) { m /= (int)a154_pr[i]; x->e[i]++; }
    r_norm(x);
}
static void r_add(A154R *a, const A154R *b) {
    A154Big bn = b->num;
    int i, t;
    for (i = 0; i < A154_NP; i++) {
        int ea = a->e[i], eb = b->e[i];
        if (ea < eb) {
            for (t = ea; t < eb; t++) b_mul_small(&a->num, a154_pr[i]);
            a->e[i] = (unsigned char)eb;
        } else if (eb < ea) {
            for (t = eb; t < ea; t++) b_mul_small(&bn, a154_pr[i]);
        }
    }
    b_add(&a->num, &bn);
    r_norm(a);
}
static void r_sub(A154R *a, const A154R *b) {
    A154R t = *b;
    if (t.num.len) t.num.neg ^= 1;
    r_add(a, &t);
}
static void r_mul(A154R *r, const A154R *a, const A154R *b) {
    int i;
    b_mul(&r->num, &a->num, &b->num);
    for (i = 0; i < A154_NP; i++) r->e[i] = (unsigned char)(a->e[i] + b->e[i]);
    r_norm(r);
}

static A154R a154_A[A154_MAXN + 3];
static A154R a154_B[A154_MAXN + 3];
static A154R a154_g[A154_MAXN + 1];
static int a154_res[A154_MAXN + 1];
static int a154_done = -1;

static void a154_compute(int N) {
    int m, j, k, i;
    A154R t, prod, sum;
    a154_init_primes();
    for (m = 0; m <= N + 1; m++) {
        r_set_small(&a154_A[m], 1);
        r_div_small(&a154_A[m], m + 1);
        for (j = m; j >= 1; j--) {
            r_sub(&a154_A[j - 1], &a154_A[j]);
            r_mul_small(&a154_A[j - 1], j);
        }
        a154_B[m] = a154_A[0];
    }
    r_set_small(&a154_g[0], 1);
    for (i = 1; i <= N; i++) {
        r_set_small(&sum, 0);
        for (k = 1; k <= i; k += 2) {
            t = a154_B[k + 1];
            r_div_small(&t, k + 1);
            r_mul(&prod, &t, &a154_g[i - k]);
            r_add(&sum, &prod);
        }
        r_div_small(&sum, i);
        a154_g[i] = sum;
    }
    for (i = 0; i <= N; i++) {
        int r = (int)b_mod_small(&a154_g[i].num, 10);
        a154_res[i] = a154_g[i].num.neg ? -r : r;
    }
    a154_done = N;
}

seq_t a(idx_t n) {
    if (n > A154_MAXN) return 0;
    if ((int)n > a154_done) {
        int N = (int)n < 80 ? 80 : (int)n;
        a154_compute(N);
    }
    return (seq_t)a154_res[(int)n];
}
