/*
 * A138758  Index of A001203(n) (continued fraction for Pi) in A000040
 *          (primes), or 0 if A001203(n) is not prime.
 * https://oeis.org/A138758
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000720(A001203(n)) * A010051(A001203(n)); the continued
 *            fraction of Pi is computed by Machin's formula in fixed-point
 *            bignums and Lehmer's continued-fraction Euclid, then prime index
 *            via a sieve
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

typedef unsigned __int128 pi138758_u128;
typedef __int128 pi138758_i128;

static uint64_t *pi138758_terms = NULL;
static size_t pi138758_cnt = 0;

static int pi138758_divsmall(const uint32_t *a, int hi, uint32_t d, uint32_t *out)
{
    uint64_t rem = 0;
    int i;
    for (i = hi; i >= 0; i--) {
        uint64_t cur = (rem << 32) | a[i];
        out[i] = (uint32_t)(cur / d);
        rem = cur % d;
    }
    i = hi;
    while (i >= 0 && out[i] == 0)
        i--;
    return i;
}

static void pi138758_series(uint32_t *pi, uint32_t *t, uint32_t *tmp, size_t W,
                            uint32_t x, uint32_t mult, int neg)
{
    uint32_t x2 = x * x;
    int hi, k;
    memset(t, 0, (W + 2) * sizeof(uint32_t));
    t[W] = mult;
    hi = pi138758_divsmall(t, (int)W, x, t);
    for (k = 0; hi >= 0; k++) {
        int th = pi138758_divsmall(t, hi, (uint32_t)(2 * k + 1), tmp);
        if (th >= 0) {
            int sub = neg ^ (k & 1);
            int i;
            if (!sub) {
                uint64_t c = 0;
                for (i = 0; i <= th; i++) {
                    uint64_t s = (uint64_t)pi[i] + tmp[i] + c;
                    pi[i] = (uint32_t)s;
                    c = s >> 32;
                }
                while (c) {
                    uint64_t s = (uint64_t)pi[i] + c;
                    pi[i] = (uint32_t)s;
                    c = s >> 32;
                    i++;
                }
            } else {
                int64_t b = 0;
                for (i = 0; i <= th; i++) {
                    int64_t s = (int64_t)pi[i] - (int64_t)tmp[i] - b;
                    b = s < 0;
                    pi[i] = (uint32_t)s;
                }
                while (b) {
                    int64_t s = (int64_t)pi[i] - b;
                    b = s < 0;
                    pi[i] = (uint32_t)s;
                    i++;
                }
            }
        }
        hi = pi138758_divsmall(t, hi, x2, t);
    }
}

static uint64_t pi138758_getbits(const uint32_t *x, size_t s)
{
    size_t li = s / 32;
    unsigned off = (unsigned)(s % 32);
    pi138758_u128 w = (pi138758_u128)x[li] | ((pi138758_u128)x[li + 1] << 32)
                      | ((pi138758_u128)x[li + 2] << 64);
    return (uint64_t)((w >> off) & (((uint64_t)1 << 62) - 1));
}

static int pi138758_cmp(const uint32_t *a, const uint32_t *b, int top)
{
    int i;
    for (i = top; i >= 0; i--) {
        if (a[i] != b[i])
            return a[i] > b[i] ? 1 : -1;
    }
    return 0;
}

static unsigned pi138758_bitlen32(uint32_t x)
{
    unsigned n = 0;
    while (x) {
        n++;
        x >>= 1;
    }
    return n;
}

static void pi138758_compute(size_t N)
{
    size_t bits = N * 37 / 10 + 320;
    size_t W = bits / 32 + 2;
    size_t ext = W + 6;
    uint32_t *pi = (uint32_t *)calloc(W + 4, sizeof(uint32_t));
    uint32_t *t = (uint32_t *)calloc(W + 4, sizeof(uint32_t));
    uint32_t *tmp = (uint32_t *)calloc(W + 4, sizeof(uint32_t));
    uint32_t *u = (uint32_t *)calloc(ext, sizeof(uint32_t));
    uint32_t *v = (uint32_t *)calloc(ext, sizeof(uint32_t));
    uint32_t *u2 = (uint32_t *)calloc(ext, sizeof(uint32_t));
    uint32_t *v2 = (uint32_t *)calloc(ext, sizeof(uint32_t));
    uint64_t *terms = (uint64_t *)malloc((N + 8) * sizeof(uint64_t));
    size_t count = 0;
    int tl;
    size_t i;

    if (!pi || !t || !tmp || !u || !v || !u2 || !v2 || !terms) {
        free(pi); free(t); free(tmp); free(u); free(v); free(u2); free(v2); free(terms);
        return;
    }
    pi138758_series(pi, t, tmp, W, 5, 16, 0);
    pi138758_series(pi, t, tmp, W, 239, 4, 1);
    for (i = 0; i <= W; i++)
        u[i] = pi[i];
    v[W] = 1;
    tl = (int)W;

    while (count < N) {
        unsigned bl;
        int vz = 1;
        size_t s;
        uint64_t uh, vh;
        int64_t A = 1, B = 0, C = 0, D = 1;

        while (tl >= 0 && u[tl] == 0)
            tl--;
        for (i = 0; i < ext; i++)
            if (v[i]) { vz = 0; break; }
        if (vz || tl < 0)
            break;
        bl = (unsigned)(32 * (size_t)tl) + pi138758_bitlen32(u[tl]);
        if (bl <= 62) {
            uint64_t x = u[0] | ((uint64_t)u[1] << 32);
            uint64_t y = v[0] | ((uint64_t)v[1] << 32);
            while (y && count < N) {
                uint64_t r = x % y;
                terms[count++] = x / y;
                x = y;
                y = r;
            }
            break;
        }
        s = bl - 62;
        uh = pi138758_getbits(u, s);
        vh = pi138758_getbits(v, s);
        {
            pi138758_i128 U = (pi138758_i128)uh, V = (pi138758_i128)vh;
            while (count < N) {
                pi138758_i128 q, q2, T;
                if (V + C == 0 || V + D == 0)
                    break;
                q = (U + A) / (V + C);
                q2 = (U + B) / (V + D);
                if (q != q2)
                    break;
                terms[count++] = (uint64_t)q;
                T = A - q * C; A = C; C = (int64_t)T;
                T = B - q * D; B = D; D = (int64_t)T;
                T = U - q * V; U = V; V = T;
            }
        }
        if (count >= N)
            break;
        if (B == 0) {
            uint64_t q = 0;
            int top = tl;
            while (pi138758_cmp(u, v, top) >= 0) {
                uint64_t est;
                uint64_t carry = 0;
                int64_t borrow = 0;
                int j;
                while (top > 0 && u[top] == 0 && v[top] == 0)
                    top--;
                {
                    unsigned b2;
                    int tt = top;
                    while (tt > 0 && u[tt] == 0)
                        tt--;
                    b2 = (unsigned)(32 * (size_t)tt) + pi138758_bitlen32(u[tt]);
                    if (b2 <= 62) {
                        uint64_t x = u[0] | ((uint64_t)u[1] << 32);
                        uint64_t y = v[0] | ((uint64_t)v[1] << 32);
                        est = y ? x / y : 1;
                    } else {
                        size_t s2 = b2 - 62;
                        uint64_t a1 = pi138758_getbits(u, s2);
                        uint64_t b1 = pi138758_getbits(v, s2);
                        est = a1 / (b1 + 1);
                    }
                }
                if (est == 0)
                    est = 1;
                for (j = 0; j <= top + 1; j++) {
                    pi138758_u128 p = (pi138758_u128)est * v[j] + carry;
                    int64_t sv;
                    carry = (uint64_t)(p >> 32);
                    sv = (int64_t)u[j] - (int64_t)(uint32_t)p - borrow;
                    borrow = sv < 0;
                    u[j] = (uint32_t)sv;
                }
                q += est;
            }
            terms[count++] = q;
            {
                uint32_t *sw = u; u = v; v = sw;
            }
        } else {
            pi138758_i128 c1 = 0, c2 = 0;
            for (i = 0; i < ext; i++) {
                pi138758_i128 a1 = (pi138758_i128)A * u[i] + (pi138758_i128)B * v[i] + c1;
                pi138758_i128 a2 = (pi138758_i128)C * u[i] + (pi138758_i128)D * v[i] + c2;
                u2[i] = (uint32_t)a1;
                v2[i] = (uint32_t)a2;
                c1 = a1 >> 32;
                c2 = a2 >> 32;
            }
            {
                uint32_t *sw = u; u = u2; u2 = sw;
                sw = v; v = v2; v2 = sw;
            }
        }
    }

    free(pi); free(t); free(tmp); free(u); free(v); free(u2); free(v2);
    free(pi138758_terms);
    pi138758_terms = terms;
    pi138758_cnt = count;
}

static unsigned char *pi138758_sv = NULL;
static uint64_t pi138758_svn = 0;

static uint64_t pi138758_pi_prime(uint64_t t, int *isp)
{
    uint64_t i, j, c = 0;
    *isp = 0;
    if (t < 2)
        return 0;
    if (pi138758_svn < t) {
        unsigned char *sv = (unsigned char *)calloc((size_t)t + 1, 1);
        if (!sv)
            return 0;
        for (i = 2; i * i <= t; i++)
            if (!sv[i])
                for (j = i * i; j <= t; j += i)
                    sv[j] = 1;
        free(pi138758_sv);
        pi138758_sv = sv;
        pi138758_svn = t;
    }
    if (pi138758_sv[t])
        return 0;
    for (i = 2; i <= t; i++)
        if (!pi138758_sv[i])
            c++;
    *isp = 1;
    return c;
}

seq_t a(idx_t n)
{
    uint64_t t;
    int isp;
    uint64_t r;
    if (n < 1)
        return (seq_t)0;
    if ((size_t)n > pi138758_cnt) {
        size_t N = (size_t)n;
        if (pi138758_cnt == 0) {
            if (N < 512)
                N = 512;
        } else if (N < pi138758_cnt + pi138758_cnt / 2) {
            N = pi138758_cnt + pi138758_cnt / 2;
        }
        pi138758_compute(N);
        if ((size_t)n > pi138758_cnt)
            return (seq_t)0;
    }
    t = pi138758_terms[n - 1];
    r = pi138758_pi_prime(t, &isp);
    return (seq_t)(isp ? r : 0);
}
