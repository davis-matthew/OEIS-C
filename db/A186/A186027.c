/*
 * A186027  Numerators of coefficients of x^2 in continued fraction expansion
 *          of A106400.
 * https://oeis.org/A186027
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(0) = 1; for n >= 1, a(n) = numerator of H(n+1)*H(n-1)/H(n)^2,
 *            where H(k) = det[A106400(i+j)]_{0<=i,j<k} (Hankel determinants,
 *            H(0) = 1). H(k) is computed exactly: elimination mod several
 *            primes, then CRT (Garner) into a fixed-width big integer, then
 *            exact gcd reduction
 * Range:     i8 n <= 52, i16 n <= 61, i32 n <= 61, i64 n <= 61, i128 n <= 61,
 *            big any n
 * Validated: partial, pass, 62 terms through n = 61 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static int bn_L = 0;            /* limbs per big integer */
static idx_t tm_HM = 0;         /* H(k) known for 0 <= k < tm_HM */
static uint32_t *tm_Hmag = 0;   /* magnitudes, tm_HM * bn_L limbs */
static int *tm_Hneg = 0;        /* signs */

static int A106400_a(idx_t k)
{
    return (__builtin_popcountll((unsigned long long)k) & 1) ? -1 : 1;
}

static int bn_cmp(const uint32_t *a, const uint32_t *b)
{
    int i;
    for (i = bn_L - 1; i >= 0; i--) {
        if (a[i] != b[i]) return a[i] < b[i] ? -1 : 1;
    }
    return 0;
}

static bool bn_iszero(const uint32_t *a)
{
    int i;
    for (i = 0; i < bn_L; i++) if (a[i]) return false;
    return true;
}

static void bn_sub(uint32_t *r, const uint32_t *a, const uint32_t *b)
{
    int i;
    int64_t br = 0;
    for (i = 0; i < bn_L; i++) {
        int64_t t = (int64_t)a[i] - (int64_t)b[i] - br;
        if (t < 0) { t += ((int64_t)1 << 32); br = 1; } else br = 0;
        r[i] = (uint32_t)t;
    }
}

static void bn_muladd_small(uint32_t *x, uint32_t m, uint32_t add)
{
    int i;
    uint64_t c = add;
    for (i = 0; i < bn_L; i++) {
        uint64_t t = (uint64_t)x[i] * m + c;
        x[i] = (uint32_t)t;
        c = t >> 32;
    }
}

static void bn_mul(uint32_t *r, const uint32_t *a, const uint32_t *b)
{
    int i, j;
    uint32_t *tmp = (uint32_t *)calloc((size_t)bn_L, sizeof(uint32_t));
    for (i = 0; i < bn_L; i++) {
        uint64_t c = 0;
        if (!a[i]) continue;
        for (j = 0; i + j < bn_L; j++) {
            uint64_t t = (uint64_t)a[i] * b[j] + tmp[i + j] + c;
            tmp[i + j] = (uint32_t)t;
            c = t >> 32;
        }
    }
    memcpy(r, tmp, (size_t)bn_L * sizeof(uint32_t));
    free(tmp);
}

static void bn_shr1(uint32_t *a)
{
    int i;
    for (i = 0; i < bn_L; i++)
        a[i] = (a[i] >> 1) | (i + 1 < bn_L ? (a[i + 1] << 31) : 0u);
}

static void bn_shl1(uint32_t *a)
{
    int i;
    for (i = bn_L - 1; i >= 0; i--)
        a[i] = (a[i] << 1) | (i > 0 ? (a[i - 1] >> 31) : 0u);
}

/* binary gcd of magnitudes; result in r */
static void bn_gcd(uint32_t *r, const uint32_t *a, const uint32_t *b)
{
    size_t sz = (size_t)bn_L * sizeof(uint32_t);
    uint32_t *u = (uint32_t *)malloc(sz);
    uint32_t *v = (uint32_t *)malloc(sz);
    int shift = 0;
    memcpy(u, a, sz);
    memcpy(v, b, sz);
    if (bn_iszero(u)) { memcpy(r, v, sz); free(u); free(v); return; }
    if (bn_iszero(v)) { memcpy(r, u, sz); free(u); free(v); return; }
    while (!(u[0] & 1) && !(v[0] & 1)) { bn_shr1(u); bn_shr1(v); shift++; }
    while (!(u[0] & 1)) bn_shr1(u);
    while (!bn_iszero(v)) {
        while (!(v[0] & 1)) bn_shr1(v);
        if (bn_cmp(u, v) > 0) { uint32_t *t = u; u = v; v = t; }
        bn_sub(v, v, u);
    }
    while (shift-- > 0) bn_shl1(u);
    memcpy(r, u, sz);
    free(u);
    free(v);
}

/* q = a / d (shift-subtract long division) */
static void bn_div(uint32_t *q, const uint32_t *a, const uint32_t *d)
{
    size_t sz = (size_t)bn_L * sizeof(uint32_t);
    uint32_t *r = (uint32_t *)calloc((size_t)bn_L, sizeof(uint32_t));
    uint32_t *qq = (uint32_t *)calloc((size_t)bn_L, sizeof(uint32_t));
    long bit;
    for (bit = (long)bn_L * 32 - 1; bit >= 0; bit--) {
        bn_shl1(r);
        r[0] |= (a[bit / 32] >> (bit % 32)) & 1u;
        if (bn_cmp(r, d) >= 0) {
            bn_sub(r, r, d);
            qq[bit / 32] |= 1u << (bit % 32);
        }
    }
    memcpy(q, qq, sz);
    free(r);
    free(qq);
}

static uint64_t tm_powmod(uint64_t b, uint64_t e, uint64_t p)
{
    uint64_t r = 1;
    b %= p;
    while (e) {
        if (e & 1) r = r * b % p;
        b = b * b % p;
        e >>= 1;
    }
    return r;
}

static bool tm_isprime32(uint64_t x)
{
    uint64_t d;
    if (x < 2) return false;
    if (x % 2 == 0) return x == 2;
    for (d = 3; d * d <= x; d += 2) if (x % d == 0) return false;
    return true;
}

/* Fill hk[1..m] with H(k) mod p; return false if some H(k) == 0 mod p */
static bool tm_hankel_mod(idx_t m, uint64_t p, uint64_t *hk, uint64_t *Mx)
{
    idx_t i, j, k;
    uint64_t h = 1;
    for (i = 0; i < m; i++)
        for (j = 0; j < m; j++)
            Mx[i * m + j] = A106400_a(i + j) > 0 ? 1 : p - 1;
    for (k = 0; k < m; k++) {
        uint64_t piv = Mx[k * m + k], inv;
        if (piv == 0) return false;
        h = h * piv % p;
        hk[k + 1] = h;
        inv = tm_powmod(piv, p - 2, p);
        for (i = k + 1; i < m; i++) {
            uint64_t f = Mx[i * m + k] * inv % p;
            if (!f) continue;
            for (j = k + 1; j < m; j++)
                Mx[i * m + j] = (Mx[i * m + j] + p - f * Mx[k * m + j] % p) % p;
        }
    }
    return true;
}

static void tm_compute(idx_t m)
{
    idx_t k;
    int bl = 0, K, LH, i, j, got;
    long B;
    idx_t t = m;
    uint64_t *primes, *res, *Mx, *v, cand;
    uint32_t *Mprod, *x, *y;
    size_t sz;

    while (t) { bl++; t >>= 1; }
    B = (long)(m * (idx_t)bl / 2) + 4;      /* Hadamard bound bits for |H(k)|, k<=m */
    LH = (int)(B / 32) + 2;
    bn_L = 2 * LH + 2;
    K = (int)(B / 30) + 2;
    sz = (size_t)bn_L * sizeof(uint32_t);

    primes = (uint64_t *)malloc((size_t)K * sizeof(uint64_t));
    res = (uint64_t *)malloc((size_t)K * (size_t)(m + 1) * sizeof(uint64_t));
    Mx = (uint64_t *)malloc((size_t)(m * m + 1) * sizeof(uint64_t));
    got = 0;
    cand = 2147483647ULL;
    while (got < K) {
        if (tm_isprime32(cand) && tm_hankel_mod(m, cand, res + (size_t)got * (m + 1), Mx)) {
            primes[got] = cand;
            res[(size_t)got * (m + 1)] = 1;
            got++;
        }
        cand -= 2;
    }
    free(Mx);

    Mprod = (uint32_t *)calloc((size_t)bn_L, sizeof(uint32_t));
    Mprod[0] = 1;
    for (i = 0; i < K; i++) bn_muladd_small(Mprod, (uint32_t)primes[i], 0);

    if (tm_Hmag) free(tm_Hmag);
    if (tm_Hneg) free(tm_Hneg);
    tm_Hmag = (uint32_t *)calloc((size_t)(m + 1) * (size_t)bn_L, sizeof(uint32_t));
    tm_Hneg = (int *)calloc((size_t)(m + 1), sizeof(int));

    v = (uint64_t *)malloc((size_t)K * sizeof(uint64_t));
    x = (uint32_t *)malloc(sz);
    y = (uint32_t *)malloc(sz);
    for (k = 0; k <= m; k++) {
        for (i = 0; i < K; i++) {
            uint64_t p = primes[i];
            uint64_t tt = res[(size_t)i * (m + 1) + k] % p;
            for (j = 0; j < i; j++) {
                uint64_t inv = tm_powmod(primes[j] % p, p - 2, p);
                tt = (tt + p - v[j] % p) % p * inv % p;
            }
            v[i] = tt;
        }
        memset(x, 0, sz);
        x[0] = (uint32_t)v[K - 1];
        for (i = K - 2; i >= 0; i--) bn_muladd_small(x, (uint32_t)primes[i], (uint32_t)v[i]);
        bn_sub(y, Mprod, x);
        if (bn_cmp(y, x) < 0) {
            memcpy(tm_Hmag + (size_t)k * bn_L, y, sz);
            tm_Hneg[k] = 1;
        } else {
            memcpy(tm_Hmag + (size_t)k * bn_L, x, sz);
            tm_Hneg[k] = 0;
        }
    }
    free(v);
    free(x);
    free(y);
    free(Mprod);
    free(primes);
    free(res);
    tm_HM = m + 1;
}

seq_t a(idx_t n)
{
    size_t sz;
    uint32_t *X, *Y, *g, *q;
    int neg, top, i;
    seq_t r = 0;
    if (n == 0) return 1;
    if (tm_HM < n + 2) {
        idx_t m = n + 1;
        if (2 * tm_HM > m) m = 2 * tm_HM;
        tm_compute(m);
    }
    sz = (size_t)bn_L * sizeof(uint32_t);
    X = (uint32_t *)malloc(sz);
    Y = (uint32_t *)malloc(sz);
    g = (uint32_t *)malloc(sz);
    q = (uint32_t *)malloc(sz);
    bn_mul(X, tm_Hmag + (size_t)(n + 1) * bn_L, tm_Hmag + (size_t)(n - 1) * bn_L);
    bn_mul(Y, tm_Hmag + (size_t)n * bn_L, tm_Hmag + (size_t)n * bn_L);
    neg = tm_Hneg[n + 1] ^ tm_Hneg[n - 1];
    bn_gcd(g, X, Y);
    bn_div(q, X, g);
    top = bn_L - 1;
    while (top > 0 && q[top] == 0) top--;
    for (i = top; i >= 0; i--) {
        if (i == top) r = (seq_t)(long long)q[i];
        else r = r * 65536 * 65536 + (seq_t)(long long)q[i];
    }
    free(X);
    free(Y);
    free(g);
    free(q);
    return neg ? -r : r;
}
