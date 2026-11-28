/*
 * A178768  Decimal expansion of real constant in an explicit counterexample
 *          to the Lagarias-Wang finiteness conjecture.
 * https://oeis.org/A178768
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  cons, nonn
 * Formula:   constant = Product_{n>=1} (1 -
 *            t(n-1)/(t(n)*t(n+1)))^((-1)^n*Fibonacci(n+1)), with t(n) =
 *            A022405(n+2) (t(0)=1, t(1)=2, t(2)=2, t(n+1) = t(n)*t(n-1) -
 *            t(n-2)); a(n) = n-th decimal digit, computed with fixed-point
 *            big arithmetic
 * Range:     u8 n <= 86, u16 n <= 86, u32 n <= 86, u64 n <= 86, u128 n <= 86,
 *            big any n
 * Validated: partial, pass, 87 terms through n = 86 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>

static void c178768_mulfull(uint32_t *r, const uint32_t *a, int la, const uint32_t *b, int lb, int lr)
{
    int i, j;
    for (i = 0; i < lr; i++) r[i] = 0;
    for (i = 0; i < la && i < lr; i++) {
        uint64_t carry = 0;
        if (a[i] == 0) continue;
        for (j = 0; j < lb && i + j < lr; j++) {
            uint64_t cur = (uint64_t)r[i + j] + (uint64_t)a[i] * b[j] + carry;
            r[i + j] = (uint32_t)cur;
            carry = cur >> 32;
        }
        if (i + lb < lr) r[i + lb] = (uint32_t)carry;
    }
}

static int c178768_cmp(const uint32_t *a, const uint32_t *b, int L)
{
    int i;
    for (i = L - 1; i >= 0; i--) {
        if (a[i] != b[i]) return a[i] > b[i] ? 1 : -1;
    }
    return 0;
}

static void c178768_sub(uint32_t *a, const uint32_t *b, int L)
{
    int i;
    int64_t borrow = 0;
    for (i = 0; i < L; i++) {
        int64_t cur = (int64_t)a[i] - (int64_t)b[i] - borrow;
        if (cur < 0) { cur += ((int64_t)1 << 32); borrow = 1; } else borrow = 0;
        a[i] = (uint32_t)cur;
    }
}

static void c178768_shl1(uint32_t *a, int L)
{
    int i;
    uint32_t c = 0;
    for (i = 0; i < L; i++) {
        uint32_t nc = a[i] >> 31;
        a[i] = (a[i] << 1) | c;
        c = nc;
    }
}

static int c178768_bits(const uint32_t *a, int L)
{
    int i;
    for (i = L - 1; i >= 0; i--) {
        if (a[i]) {
            int b = 0;
            uint32_t v = a[i];
            while (v) { b++; v >>= 1; }
            return i * 32 + b;
        }
    }
    return 0;
}

/* out (outl limbs, fraction) = num/den, requires num < den, L limbs each */
static void c178768_fracdiv(uint32_t *out, int outl, const uint32_t *num, const uint32_t *den, int L)
{
    int bit;
    uint32_t *r = (uint32_t *)malloc(sizeof(uint32_t) * (L + 1));
    memcpy(r, num, sizeof(uint32_t) * L);
    r[L] = 0;
    for (bit = 0; bit < outl; bit++) out[bit] = 0;
    for (bit = 32 * outl - 1; bit >= 0; bit--) {
        c178768_shl1(r, L + 1);
        if (r[L] != 0 || c178768_cmp(r, den, L) >= 0) {
            uint32_t *d2 = (uint32_t *)malloc(sizeof(uint32_t) * (L + 1));
            memcpy(d2, den, sizeof(uint32_t) * L);
            d2[L] = 0;
            c178768_sub(r, d2, L + 1);
            free(d2);
            out[bit / 32] |= (uint32_t)1 << (bit % 32);
        }
    }
    free(r);
}

static void c178768_fxmul(uint32_t *r, const uint32_t *a, const uint32_t *b, int F)
{
    uint32_t *tmp = (uint32_t *)malloc(sizeof(uint32_t) * 2 * F);
    c178768_mulfull(tmp, a, F, b, F, 2 * F);
    memcpy(r, tmp + F, sizeof(uint32_t) * F);
    free(tmp);
}

static void c178768_compute(int m, unsigned char *digs)
{
    int bitsNeeded = (int)((long long)m * 3322 / 1000) + 1;
    int F = bitsNeeded / 32 + 6;
    int Rlim = 32 * F + 64;
    int L = 4 * F + 16;
    int k;
    uint32_t *A = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint32_t *Bv = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint32_t *C = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint32_t *D = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint32_t *T = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint32_t *fr = (uint32_t *)calloc(F, sizeof(uint32_t));
    uint32_t *res = (uint32_t *)calloc(F, sizeof(uint32_t));
    uint32_t *bs = (uint32_t *)calloc(F, sizeof(uint32_t));
    uint32_t *Pp = (uint32_t *)calloc(F + 1, sizeof(uint32_t));
    uint32_t *Pm = (uint32_t *)calloc(F + 1, sizeof(uint32_t));
    uint32_t *X = (uint32_t *)calloc(F + 1, sizeof(uint32_t));
    uint64_t fa = 1, fb = 1; /* F(n), F(n+1) at n = 1 */
    int n;
    for (k = 0; k < F; k++) { Pp[k] = 0xFFFFFFFFu; Pm[k] = 0xFFFFFFFFu; }
    A[0] = 1; Bv[0] = 2; C[0] = 2; /* t(0), t(1), t(2) */
    for (n = 1; n < 100000; n++) {
        uint64_t e = fb; /* F(n+1) */
        uint32_t *P = (n & 1) ? Pm : Pp;
        c178768_mulfull(D, Bv, L, C, L, L); /* t(n)*t(n+1) */
        if (c178768_bits(D, L) - c178768_bits(A, L) > Rlim) break;
        memcpy(T, D, sizeof(uint32_t) * L);
        c178768_sub(T, A, L);
        c178768_fracdiv(fr, F, T, D, L);
        for (k = 0; k < F; k++) res[k] = 0xFFFFFFFFu;
        memcpy(bs, fr, sizeof(uint32_t) * F);
        {
            uint64_t ee = e;
            while (ee) {
                if (ee & 1) c178768_fxmul(res, res, bs, F);
                ee >>= 1;
                if (ee) c178768_fxmul(bs, bs, bs, F);
            }
        }
        c178768_fxmul(P, P, res, F);
        /* t(n+2) = t(n+1)*t(n) - t(n-1) */
        memcpy(T, D, sizeof(uint32_t) * L);
        c178768_sub(T, A, L);
        memcpy(A, Bv, sizeof(uint32_t) * L);
        memcpy(Bv, C, sizeof(uint32_t) * L);
        memcpy(C, T, sizeof(uint32_t) * L);
        {
            uint64_t nf = fa + fb;
            fa = fb; fb = nf;
        }
    }
    Pp[F] = 0; Pm[F] = 0;
    c178768_fracdiv(X, F, Pp, Pm, F + 1);
    for (k = 0; k < m; k++) {
        uint64_t carry = 0;
        int i;
        for (i = 0; i < F; i++) {
            uint64_t v = (uint64_t)X[i] * 10 + carry;
            X[i] = (uint32_t)v;
            carry = v >> 32;
        }
        digs[k] = (unsigned char)carry;
    }
    free(A); free(Bv); free(C); free(D); free(T); free(fr); free(res); free(bs);
    free(Pp); free(Pm); free(X);
}

seq_t a(idx_t n)
{
    static unsigned char *digs = 0;
    static size_t have = 0;
    if ((size_t)n >= have) {
        size_t m = (size_t)n + 1;
        if (m < 2 * have) m = 2 * have;
        if (m < 64) m = 64;
        if (digs) free(digs);
        digs = (unsigned char *)malloc(m);
        c178768_compute((int)m, digs);
        have = m;
    }
    return (seq_t)digs[n];
}
