/*
 * A218583  Decimal expansion of the limit of the n-fold application of the
 *          natural logarithm to A049384 as n tends to infinity.
 * https://oeis.org/A218583
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, cons
 * Formula:   limit = ln^4(w), w = 2^18*ln(5) + ln(ln(6)), by Newton iteration
 *            for ln on fixed-point numbers. a(n) = n-th decimal digit of
 *            |limit| after the point
 * Range:     u8 n <= 98, u16 n <= 98, u32 n <= 98, u64 n <= 98, u128 n <= 98,
 *            big any n
 * Validated: partial, pass, 99 terms through n = 98 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>

typedef uint32_t fx_u32;
typedef uint64_t fx_u64;

static int fx_N, fx_F;

static fx_u32 *fx_new(void) { return (fx_u32 *)calloc((size_t)fx_N, sizeof(fx_u32)); }

static void fx_one(fx_u32 *a) { memset(a, 0, sizeof(fx_u32) * fx_N); a[fx_F] = 1; }

static int fx_cmp(const fx_u32 *a, const fx_u32 *b)
{
    for (int i = fx_N - 1; i >= 0; --i) {
        if (a[i] != b[i]) return a[i] > b[i] ? 1 : -1;
    }
    return 0;
}

static void fx_add(fx_u32 *a, const fx_u32 *b)
{
    fx_u64 c = 0;
    for (int i = 0; i < fx_N; ++i) {
        c += (fx_u64)a[i] + b[i];
        a[i] = (fx_u32)c;
        c >>= 32;
    }
}

static void fx_sub(fx_u32 *a, const fx_u32 *b)
{
    int64_t br = 0;
    for (int i = 0; i < fx_N; ++i) {
        int64_t cur = (int64_t)a[i] - (int64_t)b[i] - br;
        if (cur < 0) { cur += ((int64_t)1 << 32); br = 1; } else br = 0;
        a[i] = (fx_u32)cur;
    }
}

static bool fx_zero(const fx_u32 *a)
{
    for (int i = 0; i < fx_N; ++i) if (a[i]) return false;
    return true;
}

static void fx_mul(fx_u32 *r, const fx_u32 *a, const fx_u32 *b, fx_u32 *tmp)
{
    int N = fx_N;
    memset(tmp, 0, sizeof(fx_u32) * 2 * N);
    for (int i = 0; i < N; ++i) {
        if (!a[i]) continue;
        fx_u64 carry = 0;
        for (int j = 0; j < N; ++j) {
            fx_u64 cur = (fx_u64)tmp[i + j] + (fx_u64)a[i] * b[j] + carry;
            tmp[i + j] = (fx_u32)cur;
            carry = cur >> 32;
        }
        tmp[i + N] = (fx_u32)carry;
    }
    for (int k = 0; k < N; ++k) r[k] = tmp[k + fx_F];
}

static void fx_div_small(fx_u32 *a, fx_u32 d)
{
    fx_u64 rem = 0;
    for (int i = fx_N - 1; i >= 0; --i) {
        fx_u64 cur = (rem << 32) | a[i];
        a[i] = (fx_u32)(cur / d);
        rem = cur % d;
    }
}

static void fx_mul_small(fx_u32 *a, fx_u32 m)
{
    fx_u64 c = 0;
    for (int i = 0; i < fx_N; ++i) {
        c += (fx_u64)a[i] * m;
        a[i] = (fx_u32)c;
        c >>= 32;
    }
}

static void fx_shr(fx_u32 *a, int bits)
{
    int w = bits / 32, b = bits % 32;
    for (int i = 0; i < fx_N; ++i) {
        fx_u64 lo = (i + w < fx_N) ? a[i + w] : 0;
        fx_u64 hi = (i + w + 1 < fx_N) ? a[i + w + 1] : 0;
        a[i] = (fx_u32)(((hi << 32) | lo) >> b);
    }
}

static double fx_to_double(const fx_u32 *a)
{
    double d = 0;
    int lo = fx_N - 4 < 0 ? 0 : fx_N - 4;
    for (int i = fx_N - 1; i >= lo; --i) d = d * 4294967296.0 + (double)a[i];
    return ldexp(d, 32 * lo - 32 * fx_F);
}

static void fx_from_double(fx_u32 *a, double z)
{
    memset(a, 0, sizeof(fx_u32) * fx_N);
    double ip = floor(z);
    a[fx_F] = (fx_u32)ip;
    double fr = z - ip;
    for (int k = 1; k <= 2 && fx_F - k >= 0; ++k) {
        fr *= 4294967296.0;
        double f = floor(fr);
        a[fx_F - k] = (fx_u32)f;
        fr -= f;
    }
}

/* exp(z) if !neg, exp(-z) if neg; z in [0,16) */
static void fx_exp(fx_u32 *out, const fx_u32 *z, bool neg)
{
    const int S = 36;
    fx_u32 *x = fx_new(), *term = fx_new(), *pos = fx_new(), *nacc = fx_new();
    fx_u32 *tmp = (fx_u32 *)calloc((size_t)2 * fx_N, sizeof(fx_u32));
    memcpy(x, z, sizeof(fx_u32) * fx_N);
    fx_shr(x, S);
    fx_one(term);
    fx_one(pos);
    for (fx_u32 k = 1; k < 10000000u; ++k) {
        fx_mul(term, term, x, tmp);
        fx_div_small(term, k);
        if (fx_zero(term)) break;
        if (neg && (k & 1)) fx_add(nacc, term); else fx_add(pos, term);
    }
    fx_sub(pos, nacc);
    for (int i = 0; i < S; ++i) fx_mul(pos, pos, pos, tmp);
    memcpy(out, pos, sizeof(fx_u32) * fx_N);
    free(x); free(term); free(pos); free(nacc); free(tmp);
}

/* out = |ln y| (y > 0, y != 1) by Newton iteration */
static void fx_ln(fx_u32 *out, const fx_u32 *y)
{
    double g = log(fx_to_double(y));
    bool posv = g >= 0;
    fx_u32 *z = fx_new(), *E = fx_new(), *T = fx_new(), *one = fx_new();
    fx_u32 *tmp = (fx_u32 *)calloc((size_t)2 * fx_N, sizeof(fx_u32));
    fx_one(one);
    fx_from_double(z, fabs(g));
    int bits = 32 * fx_F, e = 40, it = 2;
    while (e < bits + 64) { e *= 2; ++it; }
    for (int i = 0; i < it; ++i) {
        fx_exp(E, z, posv);
        fx_mul(T, y, E, tmp);
        bool ge = fx_cmp(T, one) >= 0;
        if (ge) fx_sub(T, one);
        else { fx_u32 *t2 = fx_new(); memcpy(t2, one, sizeof(fx_u32) * fx_N); fx_sub(t2, T); memcpy(T, t2, sizeof(fx_u32) * fx_N); free(t2); }
        bool inc = (ge == posv);
        if (inc) fx_add(z, T);
        else if (fx_cmp(z, T) >= 0) fx_sub(z, T);
        else { fx_sub(T, z); memcpy(z, T, sizeof(fx_u32) * fx_N); }
    }
    memcpy(out, z, sizeof(fx_u32) * fx_N);
    free(z); free(E); free(T); free(one); free(tmp);
}

static unsigned char *fx_cache = 0;
static size_t fx_cache_len = 0;

static void fx_compute(size_t D)
{
    size_t bits = (size_t)((D + 40) * 3.33) + 64;
    fx_F = (int)(bits / 32) + 8;
    fx_N = fx_F + 2;
    fx_u32 *a = fx_new(), *b = fx_new(), *w = fx_new(), *c = fx_new();
    a[fx_F] = 5; fx_ln(a, a);            /* ln 5 */
    fx_mul_small(a, 262144u);
    b[fx_F] = 6; fx_ln(b, b);            /* ln 6 */
    fx_ln(b, b);                         /* ln ln 6 */
    fx_add(a, b);                        /* w */
    fx_ln(a, a);
    fx_ln(a, a);
    fx_ln(a, a);
    fx_ln(a, a);                         /* |limit| = 0.0613... */
    (void)w; (void)c;
    unsigned char *res = (unsigned char *)malloc(D + 16);
    fx_u32 *f = (fx_u32 *)malloc(sizeof(fx_u32) * fx_F);
    memcpy(f, a, sizeof(fx_u32) * fx_F);
    size_t pos = 0;
    while (pos < D) {
        fx_u64 carry = 0;
        for (int i = 0; i < fx_F; ++i) {
            fx_u64 p = (fx_u64)f[i] * 1000000000ULL + carry;
            f[i] = (fx_u32)p;
            carry = p >> 32;
        }
        fx_u32 v = (fx_u32)carry;
        for (int k = 8; k >= 0; --k) { res[pos + k] = (unsigned char)(v % 10); v /= 10; }
        pos += 9;
    }
    free(f); free(a); free(b); free(w); free(c);
    if (fx_cache) free(fx_cache);
    fx_cache = res;
    fx_cache_len = D;
}

seq_t a(idx_t n)
{
    if ((size_t)n >= fx_cache_len) {
        size_t D = (size_t)n + 1;
        if (D < 200) D = 200;
        else if (D < 2 * fx_cache_len) D = 2 * fx_cache_len;
        fx_compute(D);
    }
    return (seq_t)fx_cache[(size_t)n];
}
