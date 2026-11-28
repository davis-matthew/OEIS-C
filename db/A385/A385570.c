/*
 * A385570  a(n) is the least positive integer k such that 10^(k/A386725(k))
 *          has at least n correct decimal digits of Pi.
 * https://oeis.org/A385570
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, more
 * Formula:   a(n) = least k such that, with m = A386725(k) =
 *            round(k/log_10(Pi)), the first n digits of 10^(k/m) agree with
 *            Pi. Search method: the condition is k/m in [log10(L), log10(U)),
 *            where L is Pi truncated to n digits and U = L + 10^-(n-1). The
 *            code finds the simplest fraction in that interval by conti...
 * Range:     u8 n <= 5, u16 n <= 9, u32 n <= 18, u64 n <= 18, u128 n <= 18,
 *            big any n
 * Validated: partial, pass, 18 terms through n = 18 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <string.h>

#define A385570_N 24
#define A385570_F 20

typedef struct { uint32_t d[A385570_N]; } A385570_fx;
typedef unsigned __int128 A385570_u128;

static void A385570_zero(A385570_fx *a) { memset(a->d, 0, sizeof(a->d)); }

static void A385570_set128(A385570_fx *a, A385570_u128 v)
{
    A385570_zero(a);
    a->d[A385570_F]     = (uint32_t)v;
    a->d[A385570_F + 1] = (uint32_t)(v >> 32);
    a->d[A385570_F + 2] = (uint32_t)(v >> 64);
    a->d[A385570_F + 3] = (uint32_t)(v >> 96);
}

static A385570_u128 A385570_floor128(const A385570_fx *a)
{
    return ((A385570_u128)a->d[A385570_F + 3] << 96) | ((A385570_u128)a->d[A385570_F + 2] << 64) |
           ((A385570_u128)a->d[A385570_F + 1] << 32) | (A385570_u128)a->d[A385570_F];
}

static int A385570_iszero(const A385570_fx *a)
{
    for (int i = 0; i < A385570_N; i++) if (a->d[i]) return 0;
    return 1;
}

static int A385570_cmp(const A385570_fx *a, const A385570_fx *b)
{
    for (int i = A385570_N - 1; i >= 0; i--) {
        if (a->d[i] != b->d[i]) return a->d[i] < b->d[i] ? -1 : 1;
    }
    return 0;
}

static void A385570_add(A385570_fx *a, const A385570_fx *b)
{
    uint64_t c = 0;
    for (int i = 0; i < A385570_N; i++) {
        uint64_t cur = (uint64_t)a->d[i] + b->d[i] + c;
        a->d[i] = (uint32_t)cur;
        c = cur >> 32;
    }
}

static void A385570_sub(A385570_fx *a, const A385570_fx *b) /* a >= b */
{
    int64_t br = 0;
    for (int i = 0; i < A385570_N; i++) {
        int64_t cur = (int64_t)a->d[i] - (int64_t)b->d[i] - br;
        if (cur < 0) { cur += ((int64_t)1 << 32); br = 1; } else br = 0;
        a->d[i] = (uint32_t)cur;
    }
}

static void A385570_mul_u32(A385570_fx *a, uint32_t v)
{
    uint64_t c = 0;
    for (int i = 0; i < A385570_N; i++) {
        uint64_t cur = (uint64_t)a->d[i] * v + c;
        a->d[i] = (uint32_t)cur;
        c = cur >> 32;
    }
}

static void A385570_div_u32(A385570_fx *a, uint32_t v)
{
    uint64_t rem = 0;
    for (int i = A385570_N - 1; i >= 0; i--) {
        uint64_t cur = (rem << 32) | a->d[i];
        a->d[i] = (uint32_t)(cur / v);
        rem = cur % v;
    }
}

static void A385570_mul(const A385570_fx *a, const A385570_fx *b, A385570_fx *r)
{
    uint32_t t[2 * A385570_N];
    memset(t, 0, sizeof(t));
    for (int i = 0; i < A385570_N; i++) {
        uint64_t carry = 0;
        for (int j = 0; j < A385570_N; j++) {
            uint64_t cur = (uint64_t)t[i + j] + (uint64_t)a->d[i] * b->d[j] + carry;
            t[i + j] = (uint32_t)cur;
            carry = cur >> 32;
        }
        t[i + A385570_N] = (uint32_t)carry;
    }
    for (int k = 0; k < A385570_N; k++) r->d[k] = t[k + A385570_F];
}

static void A385570_div(const A385570_fx *a, const A385570_fx *b, A385570_fx *q)
{
    uint32_t r[A385570_N + 1];
    memset(r, 0, sizeof(r));
    A385570_zero(q);
    if (A385570_iszero(b)) return;
    int total = A385570_N * 32 + A385570_F * 32;
    for (int i = total - 1; i >= 0; i--) {
        uint32_t carry = 0;
        for (int j = 0; j <= A385570_N; j++) {
            uint32_t nc = r[j] >> 31;
            r[j] = (r[j] << 1) | carry;
            carry = nc;
        }
        int sh = i - A385570_F * 32;
        if (sh >= 0) r[0] |= (a->d[sh >> 5] >> (sh & 31)) & 1u;
        int ge = 0;
        if (r[A385570_N]) ge = 1;
        else {
            ge = 1;
            for (int j = A385570_N - 1; j >= 0; j--) {
                if (r[j] != b->d[j]) { ge = r[j] > b->d[j]; break; }
            }
        }
        if (ge) {
            int64_t br = 0;
            for (int j = 0; j <= A385570_N; j++) {
                int64_t cur = (int64_t)r[j] - (j < A385570_N ? (int64_t)b->d[j] : 0) - br;
                if (cur < 0) { cur += ((int64_t)1 << 32); br = 1; } else br = 0;
                r[j] = (uint32_t)cur;
            }
            if (i < A385570_N * 32) q->d[i >> 5] |= 1u << (i & 31);
        }
    }
}

/* sum of 1/((2j+1) q^(2j+1)), alternating if alt */
static void A385570_series_inv(uint32_t q, int alt, A385570_fx *out)
{
    A385570_fx term, sum, t;
    A385570_zero(&sum);
    A385570_set128(&term, 1);
    A385570_div_u32(&term, q);
    for (uint32_t j = 0; !A385570_iszero(&term); j++) {
        t = term;
        A385570_div_u32(&t, 2 * j + 1);
        if (alt && (j & 1)) A385570_sub(&sum, &t);
        else A385570_add(&sum, &t);
        A385570_div_u32(&term, q * q);
    }
    *out = sum;
}

static void A385570_pi(A385570_fx *p)
{
    A385570_fx a, b;
    A385570_series_inv(5, 1, &a);
    A385570_series_inv(239, 1, &b);
    A385570_mul_u32(&a, 16);
    A385570_mul_u32(&b, 4);
    A385570_sub(&a, &b);
    *p = a;
}

static void A385570_ln10(A385570_fx *r)
{
    A385570_fx a, b;
    A385570_series_inv(3, 0, &a);   /* ln2 = 2 atanh(1/3) */
    A385570_mul_u32(&a, 6);         /* 3*ln2 */
    A385570_series_inv(9, 0, &b);   /* ln(5/4) = 2 atanh(1/9) */
    A385570_mul_u32(&b, 2);
    A385570_add(&a, &b);
    *r = a;
}

static void A385570_ln(const A385570_fx *x, A385570_fx *r) /* x > 1 */
{
    A385570_fx one, num, den, z, z2, term, sum, t;
    A385570_set128(&one, 1);
    num = *x; A385570_sub(&num, &one);
    den = *x; A385570_add(&den, &one);
    A385570_div(&num, &den, &z);
    A385570_mul(&z, &z, &z2);
    term = z;
    A385570_zero(&sum);
    for (uint32_t j = 0; !A385570_iszero(&term); j++) {
        t = term;
        A385570_div_u32(&t, 2 * j + 1);
        A385570_add(&sum, &t);
        A385570_mul(&term, &z2, &term);
    }
    A385570_add(&sum, &sum);
    *r = sum;
}

static void A385570_log10(const A385570_fx *x, const A385570_fx *l10, A385570_fx *r)
{
    A385570_fx l;
    A385570_ln(x, &l);
    A385570_div(&l, l10, r);
}

static A385570_fx A385570_c, A385570_lo, A385570_hi;

static int A385570_check(A385570_u128 k)
{
    A385570_fx kf, t, half, mf, mlo, mhi;
    A385570_set128(&kf, k);
    A385570_div(&kf, &A385570_c, &t);
    A385570_zero(&half);
    half.d[A385570_F - 1] = 0x80000000u;
    A385570_add(&t, &half);
    A385570_u128 m = A385570_floor128(&t);
    if (m == 0) return 0;
    A385570_set128(&mf, m);
    A385570_mul(&A385570_lo, &mf, &mlo);
    A385570_mul(&A385570_hi, &mf, &mhi);
    return A385570_cmp(&mlo, &kf) < 0 && A385570_cmp(&kf, &mhi) < 0;
}

seq_t a(idx_t n)
{
    int nd = (int)n;
    if (nd < 1) nd = 1;
    if (nd > 90) nd = 90;
    A385570_fx pi, l10, frac, R, L, U, P, tmp, one;
    A385570_pi(&pi);
    A385570_ln10(&l10);
    A385570_log10(&pi, &l10, &A385570_c);

    int dig[100];
    dig[0] = (int)pi.d[A385570_F];
    frac = pi;
    for (int i = 0; i < A385570_N - A385570_F; i++) frac.d[A385570_F + i] = 0;
    for (int i = 1; i < nd; i++) {
        A385570_mul_u32(&frac, 10);
        dig[i] = (int)frac.d[A385570_F];
        frac.d[A385570_F] = 0;
    }
    A385570_zero(&R);
    for (int i = nd - 1; i >= 1; i--) {
        A385570_set128(&tmp, (A385570_u128)dig[i]);
        A385570_add(&R, &tmp);
        A385570_div_u32(&R, 10);
    }
    A385570_set128(&tmp, (A385570_u128)dig[0]);
    L = R; A385570_add(&L, &tmp);
    A385570_set128(&P, 1);
    for (int i = 1; i < nd; i++) A385570_div_u32(&P, 10);
    U = L; A385570_add(&U, &P);

    A385570_log10(&L, &l10, &A385570_lo);
    A385570_log10(&U, &l10, &A385570_hi);

    /* simplest fraction in (lo, hi) via continued fractions */
    A385570_fx x = A385570_lo, y = A385570_hi, nx, ny;
    A385570_set128(&one, 1);
    A385570_u128 cf[400];
    int cnt = 0;
    while (cnt < 390) {
        A385570_u128 fxv = A385570_floor128(&x), fyv = A385570_floor128(&y);
        if (fxv != fyv) { cf[cnt++] = (fxv < fyv ? fxv : fyv) + 1; break; }
        cf[cnt++] = fxv;
        for (int i = 0; i < 4; i++) { x.d[A385570_F + i] = 0; y.d[A385570_F + i] = 0; }
        if (A385570_iszero(&x) || A385570_iszero(&y)) { cf[cnt - 1] += 1; break; }
        A385570_div(&one, &y, &nx);
        A385570_div(&one, &x, &ny);
        x = nx; y = ny;
    }
    A385570_u128 num = cf[cnt - 1], den = 1;
    for (int i = cnt - 2; i >= 0; i--) {
        A385570_u128 nn = cf[i] * num + den;
        den = num;
        num = nn;
    }
    A385570_u128 k = num;
    if (k < 1) k = 1;
    while (!A385570_check(k)) k++;
    return (seq_t)k;
}
