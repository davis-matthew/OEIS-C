/*
 * A083213  Record values in A083206.
 * https://oeis.org/A083213
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A083206(A083212(n)). Search: scan m = 1, 2, 3, ... and
 *            keep each new record of A083206(m) = number of subsets of the
 *            divisors of m other than m that sum to sigma(m)/2 - m. d(m) and
 *            sigma(m) come from a sieve. Stanley's bound and a floating-point
 *            estimate rule out most m. The DP is exact (m...
 * Range:     u8 n <= 6, u16 n <= 9, u32 n <= 13, u64 n <= 17, u128 n <= 26,
 *            big any n
 * Validated: full, pass, 30 terms through n = 30 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAXL 8
#define REC_CAP 512

static uint64_t rec_limbs[REC_CAP][MAXL];
static double rec_est[REC_CAP];
static int rec_cnt = 0;
static uint64_t scanned = 0;

static uint64_t sv_lim = 0;
static uint32_t *sv_d = NULL;
static uint64_t *sv_s = NULL;

static void sieve_to(uint64_t L)
{
    free(sv_d); free(sv_s);
    sv_d = (uint32_t *)calloc((size_t)L + 1, sizeof(uint32_t));
    sv_s = (uint64_t *)calloc((size_t)L + 1, sizeof(uint64_t));
    for (uint64_t i = 1; i <= L; ++i)
        for (uint64_t j = i; j <= L; j += i) { sv_d[j]++; sv_s[j] += i; }
    sv_lim = L;
}

/* stan[k] = central coefficient of prod_{i=1..k}(1+x^i): max #subsets of k distinct
   positive integers with a given sum (Stanley) */
static double *stan = NULL;
static int stanK = -1;

static double stanley(int k)
{
    if (k > stanK) {
        int K = k + 64;
        size_t N = (size_t)K * (K + 1) / 2 + 1;
        double *p = (double *)calloc(N, sizeof(double));
        free(stan);
        stan = (double *)calloc((size_t)K + 1, sizeof(double));
        p[0] = 1.0;
        stan[0] = 1.0;
        for (int i = 1; i <= K; ++i) {
            size_t top = (size_t)i * (i + 1) / 2;
            for (size_t s = top; s >= (size_t)i; --s) p[s] += p[s - i];
            stan[i] = p[top / 2];
        }
        free(p);
        stanK = K;
    }
    return stan[k];
}

static double *dbuf = NULL;
static size_t dcap = 0;
static uint64_t *lbuf = NULL;
static size_t lcap = 0;

static double count_est(const uint64_t *dv, size_t k, uint64_t T)
{
    if (dcap < T + 1) { free(dbuf); dcap = T + 1; dbuf = (double *)malloc(dcap * sizeof(double)); }
    double *dp = dbuf;
    for (uint64_t s = 0; s <= T; ++s) dp[s] = 0.0;
    dp[0] = 1.0;
    uint64_t R = 0, P = 0;
    for (size_t j = 0; j < k; ++j) R += dv[j];
    if (R < T) return 0.0;
    for (size_t j = 0; j < k; ++j) {
        uint64_t d = dv[j];
        R -= d; P += d;
        uint64_t hi = P < T ? P : T;
        uint64_t lo = T > R ? T - R : 0;
        if (lo < d) lo = d;
        for (uint64_t s = hi; s >= lo && s >= d; --s) {
            dp[s] += dp[s - d];
            if (s == 0) break;
        }
    }
    return dp[T];
}

static void count_exact(const uint64_t *dv, size_t k, uint64_t T, int L, uint64_t *out)
{
    size_t need = (size_t)(T + 1) * L;
    if (lcap < need) { free(lbuf); lcap = need; lbuf = (uint64_t *)malloc(lcap * sizeof(uint64_t)); }
    uint64_t *dp = lbuf;
    memset(dp, 0, need * sizeof(uint64_t));
    dp[0] = 1;
    uint64_t R = 0, P = 0;
    for (size_t j = 0; j < k; ++j) R += dv[j];
    if (R >= T) {
        for (size_t j = 0; j < k; ++j) {
            uint64_t d = dv[j];
            R -= d; P += d;
            uint64_t hi = P < T ? P : T;
            uint64_t lo = T > R ? T - R : 0;
            if (lo < d) lo = d;
            for (uint64_t s = hi; s >= lo && s >= d; --s) {
                uint64_t *x = dp + (size_t)s * L;
                const uint64_t *y = dp + (size_t)(s - d) * L;
                uint64_t carry = 0;
                for (int w = 0; w < L; ++w) {
                    uint64_t t = x[w] + y[w];
                    uint64_t c1 = t < x[w];
                    uint64_t u = t + carry;
                    uint64_t c2 = u < t;
                    x[w] = u;
                    carry = c1 | c2;
                }
                if (s == 0) break;
            }
        }
    }
    for (int w = 0; w < MAXL; ++w)
        out[w] = (w < L) ? dp[(size_t)T * L + w] : 0;
}

static int limb_cmp(const uint64_t *x, const uint64_t *y)
{
    for (int w = MAXL - 1; w >= 0; --w) {
        if (x[w] != y[w]) return x[w] > y[w] ? 1 : -1;
    }
    return 0;
}

static double limb_to_double(const uint64_t *x)
{
    double v = 0.0;
    for (int w = MAXL - 1; w >= 0; --w) v = v * 18446744073709551616.0 + (double)x[w];
    return v;
}

seq_t a(idx_t n)
{
    static uint64_t dv[4096], big[4096];
    while ((idx_t)rec_cnt < n && rec_cnt < REC_CAP) {
        uint64_t m = ++scanned;
        if (m > sv_lim) {
            uint64_t L = sv_lim ? sv_lim * 2 : 65536;
            while (L < m) L *= 2;
            sieve_to(L);
        }
        if (m == 1) {
            memset(rec_limbs[0], 0, sizeof(rec_limbs[0]));
            rec_est[0] = 0.0;
            rec_cnt = 1;
            continue;
        }
        uint64_t sg = sv_s[m];
        if (sg & 1) continue;
        uint64_t half = sg / 2;
        if (half < m) continue;
        uint64_t T = half - m;
        int kk = (int)sv_d[m] - 1;
        double cur = rec_est[rec_cnt - 1];
        if (stanley(kk) < cur * 0.999) continue;

        /* divisors other than m, at most T, ascending */
        size_t ns = 0, nb = 0;
        for (uint64_t i = 1; i * i <= m; ++i) {
            if (m % i == 0) {
                dv[ns++] = i;
                if (i != m / i) big[nb++] = m / i;
            }
        }
        size_t k = 0;
        for (size_t i = 0; i < ns; ++i) if (dv[i] != m && dv[i] <= T) dv[k++] = dv[i];
        for (size_t i = nb; i-- > 0;) if (big[i] != m && big[i] <= T) dv[k++] = big[i];

        double est = count_est(dv, k, T);
        if (est <= 0.0 || est < cur * (1.0 - 1e-9)) continue;

        int L = (int)(k / 64) + 1;
        if (L > MAXL) L = MAXL;
        uint64_t val[MAXL];
        count_exact(dv, k, T, L, val);
        if (limb_cmp(val, rec_limbs[rec_cnt - 1]) > 0) {
            memcpy(rec_limbs[rec_cnt], val, sizeof(val));
            rec_est[rec_cnt] = limb_to_double(val);
            rec_cnt++;
        }
    }
    if (n < 1 || n > (idx_t)rec_cnt) return 0;
    const uint64_t *x = rec_limbs[n - 1];
    seq_t v = 0;
    for (int w = MAXL - 1; w >= 0; --w)
        for (int b = 7; b >= 0; --b)
            v = v * 256 + (seq_t)((x[w] >> (8 * b)) & 255);
    return v;
}
