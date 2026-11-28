/*
 * A380794  Decimal expansion of the obtuse vertex angle, in radians, in a
 *          triakis icosahedron face.
 * https://oeis.org/A380794
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, cons, easy
 * Formula:   a(n) = n-th digit of arccos(-3*phi/10) = Pi/2 +
 *            arcsin(3*phi/10); arcsin series summed exactly in Q(sqrt5)
 *            fixed-point, Pi by Machin
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define ACS_B 1000000000u

static void acs_div_small(uint32_t *x, size_t L, uint32_t d) {
    uint64_t rem = 0;
    for (size_t i = 0; i < L; i++) {
        uint64_t v = rem * ACS_B + x[i];
        x[i] = (uint32_t)(v / d);
        rem = v % d;
    }
}

static void acs_mul_small(uint32_t *x, size_t L, uint32_t m) {
    uint64_t carry = 0;
    for (size_t i = L; i > 0; i--) {
        uint64_t v = (uint64_t)x[i - 1] * m + carry;
        x[i - 1] = (uint32_t)(v % ACS_B);
        carry = v / ACS_B;
    }
}

static void acs_add(uint32_t *a, const uint32_t *b, size_t L) {
    uint32_t carry = 0;
    for (size_t i = L; i > 0; i--) {
        uint32_t v = a[i - 1] + b[i - 1] + carry;
        if (v >= ACS_B) { v -= ACS_B; carry = 1; } else carry = 0;
        a[i - 1] = v;
    }
}

static void acs_sub(uint32_t *a, const uint32_t *b, size_t L) {
    int64_t borrow = 0;
    for (size_t i = L; i > 0; i--) {
        int64_t v = (int64_t)a[i - 1] - (int64_t)b[i - 1] - borrow;
        if (v < 0) { v += ACS_B; borrow = 1; } else borrow = 0;
        a[i - 1] = (uint32_t)v;
    }
}

static int acs_is_zero(const uint32_t *x, size_t L) {
    for (size_t i = 0; i < L; i++) if (x[i]) return 0;
    return 1;
}

static void acs_mul(uint32_t *out, const uint32_t *X, const uint32_t *Y, size_t L) {
    uint32_t *acc = (uint32_t *)calloc(L + 1, sizeof(uint32_t));
    for (size_t i = 0; i < L; i++) {
        if (X[i] == 0) continue;
        size_t jmax = L - i;
        if (jmax > L - 1) jmax = L - 1;
        uint64_t carry = 0;
        for (size_t j = jmax + 1; j > 0; j--) {
            size_t k = i + j - 1;
            uint64_t v = (uint64_t)acc[k] + (uint64_t)X[i] * Y[j - 1] + carry;
            acc[k] = (uint32_t)(v % ACS_B);
            carry = v / ACS_B;
        }
        size_t k = i;
        while (carry && k > 0) {
            k--;
            uint64_t v = (uint64_t)acc[k] + carry;
            acc[k] = (uint32_t)(v % ACS_B);
            carry = v / ACS_B;
        }
    }
    memcpy(out, acc, L * sizeof(uint32_t));
    free(acc);
}

/* atan(1/x) into out */
static void acs_atan_inv(uint32_t *out, size_t L, uint32_t x) {
    uint32_t *term = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint32_t *tmp = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint32_t *neg = (uint32_t *)calloc(L, sizeof(uint32_t));
    memset(out, 0, L * sizeof(uint32_t));
    term[0] = 1;
    acs_div_small(term, L, x);
    memcpy(out, term, L * sizeof(uint32_t));
    uint32_t x2 = x * x;
    for (uint32_t k = 1; !acs_is_zero(term, L); k++) {
        acs_div_small(term, L, x2);
        memcpy(tmp, term, L * sizeof(uint32_t));
        acs_div_small(tmp, L, 2 * k + 1);
        if (k & 1) acs_add(neg, tmp, L); else acs_add(out, tmp, L);
    }
    acs_sub(out, neg, L);
    free(term); free(tmp); free(neg);
}

static uint32_t *acs_val = NULL;
static size_t acs_L = 0;

static void acs_compute(size_t T) {
    size_t L = T / 9 + 5;
    uint32_t *r = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint32_t *q = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint32_t *t = (uint32_t *)calloc(L, sizeof(uint32_t));
    r[1] = 447213595u; r[2] = 499957939u;
    size_t prec = 15;
    while (prec < T + 20) {
        prec *= 2;
        acs_mul(q, r, r, L);
        acs_mul_small(q, L, 5);
        memset(t, 0, L * sizeof(uint32_t));
        t[0] = 3;
        acs_sub(t, q, L);
        acs_mul(r, r, t, L);
        acs_div_small(r, L, 2);
    }
    uint32_t *s5 = r;
    acs_mul_small(s5, L, 5); /* sqrt(5) */

    /* arcsin(c) = Sa + Sb*sqrt5 */
    uint32_t *a = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint32_t *b = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint32_t *Sa = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint32_t *Sb = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint32_t *na = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint32_t *nb = (uint32_t *)calloc(L, sizeof(uint32_t));
    a[0] = 3; acs_div_small(a, L, 20);
    memcpy(b, a, L * sizeof(uint32_t));
    memcpy(Sa, a, L * sizeof(uint32_t));
    memcpy(Sb, b, L * sizeof(uint32_t));
    for (uint32_t k = 1; !(acs_is_zero(a, L) && acs_is_zero(b, L)); k++) {
        memcpy(na, a, L * sizeof(uint32_t));
        acs_mul_small(na, L, 3);
        memcpy(t, b, L * sizeof(uint32_t));
        acs_mul_small(t, L, 5);
        acs_add(na, t, L);
        memcpy(nb, b, L * sizeof(uint32_t));
        acs_mul_small(nb, L, 3);
        acs_add(nb, a, L);
        acs_mul_small(na, L, 9 * (2 * k - 1));
        acs_mul_small(nb, L, 9 * (2 * k - 1));
        acs_div_small(na, L, 400 * k);
        acs_div_small(nb, L, 400 * k);
        memcpy(a, na, L * sizeof(uint32_t));
        memcpy(b, nb, L * sizeof(uint32_t));
        memcpy(t, a, L * sizeof(uint32_t));
        acs_div_small(t, L, 2 * k + 1);
        acs_add(Sa, t, L);
        memcpy(t, b, L * sizeof(uint32_t));
        acs_div_small(t, L, 2 * k + 1);
        acs_add(Sb, t, L);
    }
    acs_mul(q, Sb, s5, L);
    acs_add(Sa, q, L);

    /* Pi */
    uint32_t *p1 = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint32_t *p2 = (uint32_t *)calloc(L, sizeof(uint32_t));
    acs_atan_inv(p1, L, 5);
    acs_atan_inv(p2, L, 239);
    acs_mul_small(p1, L, 16);
    acs_mul_small(p2, L, 4);
    acs_sub(p1, p2, L);
    acs_div_small(p1, L, 2);
    acs_add(Sa, p1, L);

    free(r); free(q); free(t); free(a); free(b); free(na); free(nb);
    free(Sb); free(p1); free(p2);
    free(acs_val);
    acs_val = Sa;
    acs_L = L;
}

seq_t a(idx_t n) {
    if (n == 0) return 0;
    size_t nn = (size_t)n;
    if (acs_val == NULL || 1 + (nn >= 2 ? (nn - 2) / 9 : 0) + 4 > acs_L) {
        size_t T = nn + 40;
        if (acs_val != NULL && T < acs_L * 9 * 2) T = acs_L * 9 * 2;
        if (T < 100) T = 100;
        acs_compute(T);
    }
    if (nn == 1) return (seq_t)(acs_val[0] % 10);
    size_t f = nn - 2;
    size_t li = 1 + f / 9;
    unsigned pos = (unsigned)(f % 9);
    uint32_t v = acs_val[li];
    for (unsigned i = 0; i < 8 - pos; i++) v /= 10;
    return (seq_t)(v % 10);
}
