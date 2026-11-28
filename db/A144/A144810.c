/*
 * A144810  Decimal expansion of the constant c= 1.240554576397679299452...
 *          arising in A144787.
 * https://oeis.org/A144810
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  cons, nonn
 * Formula:   c = lim_{n->oo} A144787(n)^(1/3^n), where A144787(1) = 2 and
 *            A144787(n+1) = A144787(n)^3 - A144787(n) + 1; a(n) =
 *            floor(c*10^(n-1)) mod 10. Computed as A144787(k)^(1/3^k) for
 *            large k, by k successive cube roots in fixed point
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>

typedef uint32_t A144810_u32;
typedef uint64_t A144810_u64;

static void A144810_fx_mul(A144810_u32 *r, const A144810_u32 *a, const A144810_u32 *b,
                           size_t n, A144810_u32 *tmp)
{
    size_t i, j;
    memset(tmp, 0, 2 * n * sizeof(A144810_u32));
    for (i = 0; i < n; i++) {
        A144810_u64 carry = 0, ai = a[i];
        if (!ai) continue;
        for (j = 0; j < n; j++) {
            A144810_u64 cur = (A144810_u64)tmp[i + j] + ai * b[j] + carry;
            tmp[i + j] = (A144810_u32)cur;
            carry = cur >> 32;
        }
        tmp[i + n] = (A144810_u32)carry;
    }
    for (i = 0; i < n; i++) r[i] = tmp[n - 1 + i];
}

static A144810_u32 *A144810_big_mul(const A144810_u32 *a, size_t na, const A144810_u32 *b, size_t nb)
{
    size_t i, j;
    A144810_u32 *r = (A144810_u32 *)calloc(na + nb, sizeof(A144810_u32));
    for (i = 0; i < na; i++) {
        A144810_u64 carry = 0, ai = a[i];
        for (j = 0; j < nb; j++) {
            A144810_u64 cur = (A144810_u64)r[i + j] + ai * b[j] + carry;
            r[i + j] = (A144810_u32)cur;
            carry = cur >> 32;
        }
        r[i + nb] = (A144810_u32)carry;
    }
    return r;
}

static long A144810_bitlen(const A144810_u32 *x, size_t n)
{
    A144810_u32 t = x[n - 1];
    long b = 0;
    while (t) { b++; t >>= 1; }
    return (long)(32 * (n - 1)) + b;
}

/* one fixed-point Newton step for y ~ x^(-1/3) at n limbs */
static void A144810_newton(A144810_u32 *y, const A144810_u32 *xs, size_t n,
                           A144810_u32 *t, A144810_u32 *t2, A144810_u32 *d, A144810_u32 *tmp)
{
    size_t i;
    A144810_u64 rem;
    A144810_u64 borrow;
    A144810_fx_mul(t, y, y, n, tmp);
    A144810_fx_mul(t2, t, y, n, tmp);
    A144810_fx_mul(t, xs, t2, n, tmp);
    /* d = 4 - t */
    borrow = 0;
    for (i = 0; i < n; i++) {
        A144810_u64 four = (i == n - 1) ? 4u : 0u;
        A144810_u64 sub = (A144810_u64)t[i] + borrow;
        if (four >= sub) { d[i] = (A144810_u32)(four - sub); borrow = 0; }
        else { d[i] = (A144810_u32)(((A144810_u64)1 << 32) + four - sub); borrow = 1; }
    }
    A144810_fx_mul(t, y, d, n, tmp);
    rem = 0;
    for (i = n; i-- > 0;) {
        A144810_u64 cur = (rem << 32) | t[i];
        y[i] = (A144810_u32)(cur / 3);
        rem = cur % 3;
    }
}

static void A144810_cbrt_step(A144810_u32 *M, size_t N, long F, long *e,
                              A144810_u32 *y, A144810_u32 *t, A144810_u32 *t2,
                              A144810_u32 *d, A144810_u32 *tmp)
{
    size_t i, n;
    long acc;
    int r = (int)(*e % 3);
    double xd, yd, fr;
    if (r) {
        A144810_u32 carry = 0;
        for (i = 0; i < N; i++) {
            A144810_u32 nc = M[i] >> (32 - r);
            M[i] = (M[i] << r) | carry;
            carry = nc;
        }
    }
    *e = (*e - r) / 3;
    xd = (double)M[N - 1] + (double)M[N - 2] / 4294967296.0 + (double)M[N - 3] / 18446744073709551616.0;
    yd = pow(xd, -1.0 / 3.0);
    memset(y, 0, N * sizeof(A144810_u32));
    {
        A144810_u32 ip = (A144810_u32)yd, l1, l0;
        fr = (yd - (double)ip) * 4294967296.0;
        l1 = (A144810_u32)fr;
        fr = (fr - (double)l1) * 4294967296.0;
        l0 = (A144810_u32)fr;
        y[2] = ip; y[1] = l1; y[0] = l0;
    }
    n = 3;
    acc = 44;
    for (;;) {
        size_t n2 = (size_t)((2 * acc) / 32 + 2), k;
        if (n2 > N) n2 = N;
        if (n2 < n) n2 = n;
        if (n2 > n) {
            size_t dd = n2 - n;
            for (k = n; k-- > 0;) y[k + dd] = y[k];
            for (k = 0; k < dd; k++) y[k] = 0;
            n = n2;
        }
        A144810_newton(y, M + (N - n), n, t, t2, d, tmp);
        acc = 2 * acc - 8;
        if (n == N && acc >= F + 8) break;
    }
    A144810_fx_mul(t, y, y, N, tmp);
    A144810_fx_mul(t2, M, t, N, tmp);
    memcpy(M, t2, N * sizeof(A144810_u32));
}

static unsigned char *A144810_digs = NULL;
static size_t A144810_ndig = 0;

static void A144810_compute(size_t D)
{
    size_t W = (size_t)((D * 3322ull / 1000ull + 64) / 32 + 2);
    size_t N = W + 1, i, nx = 1;
    long F = (long)(32 * W), L, k = 1, e;
    A144810_u32 *x = (A144810_u32 *)malloc(sizeof(A144810_u32));
    A144810_u32 *M, *y, *t, *t2, *d, *tmp, *f;
    unsigned char *out;
    size_t pos;
    x[0] = 2;
    while (A144810_bitlen(x, nx) <= F / 2 + 8) {
        A144810_u32 *x2 = A144810_big_mul(x, nx, x, nx);
        A144810_u32 *x3 = A144810_big_mul(x2, 2 * nx, x, nx);
        size_t n3 = 3 * nx;
        A144810_u64 borrow = 0, carry = 1;
        for (i = 0; i < n3; i++) {
            A144810_u64 s = (A144810_u64)(i < nx ? x[i] : 0) + borrow;
            if ((A144810_u64)x3[i] >= s) { x3[i] = (A144810_u32)(x3[i] - s); borrow = 0; }
            else { x3[i] = (A144810_u32)(((A144810_u64)1 << 32) + x3[i] - s); borrow = 1; }
        }
        for (i = 0; i < n3 && carry; i++) {
            A144810_u64 s = (A144810_u64)x3[i] + carry;
            x3[i] = (A144810_u32)s;
            carry = s >> 32;
        }
        while (n3 > 1 && x3[n3 - 1] == 0) n3--;
        free(x2); free(x);
        x = x3; nx = n3;
        k++;
    }
    L = A144810_bitlen(x, nx);
    M = (A144810_u32 *)calloc(N, sizeof(A144810_u32));
    for (i = 0; i < 32 * N; i++) {
        long s = (long)i + (L - 1 - F);
        if (s >= 0 && s < L && ((x[s >> 5] >> (s & 31)) & 1u))
            M[i >> 5] |= (A144810_u32)1 << (i & 31);
    }
    e = L - 1;
    free(x);
    y = (A144810_u32 *)calloc(N, sizeof(A144810_u32));
    t = (A144810_u32 *)calloc(N, sizeof(A144810_u32));
    t2 = (A144810_u32 *)calloc(N, sizeof(A144810_u32));
    d = (A144810_u32 *)calloc(N, sizeof(A144810_u32));
    tmp = (A144810_u32 *)calloc(2 * N, sizeof(A144810_u32));
    for (i = 0; i < (size_t)k; i++)
        A144810_cbrt_step(M, N, F, &e, y, t, t2, d, tmp);

    out = (unsigned char *)malloc(D + 16);
    out[0] = (unsigned char)M[W];
    f = (A144810_u32 *)malloc(W * sizeof(A144810_u32));
    memcpy(f, M, W * sizeof(A144810_u32));
    pos = 1;
    while (pos < D + 9) {
        A144810_u64 carry = 0;
        A144810_u32 chunk;
        int j;
        for (i = 0; i < W; i++) {
            A144810_u64 p = (A144810_u64)f[i] * 1000000000ull + carry;
            f[i] = (A144810_u32)p;
            carry = p >> 32;
        }
        chunk = (A144810_u32)carry;
        for (j = 8; j >= 0; j--) {
            if (pos + (size_t)j < D + 16) out[pos + j] = (unsigned char)(chunk % 10);
            chunk /= 10;
        }
        pos += 9;
    }
    free(f); free(M); free(y); free(t); free(t2); free(d); free(tmp);
    free(A144810_digs);
    A144810_digs = out;
    A144810_ndig = D;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if ((size_t)n > A144810_ndig) {
        size_t D = (size_t)n;
        if (D < 2 * A144810_ndig) D = 2 * A144810_ndig;
        if (D < 100) D = 100;
        A144810_compute(D);
    }
    return (seq_t)A144810_digs[(size_t)n - 1];
}
