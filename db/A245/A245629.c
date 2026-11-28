/*
 * A245629  Numbers n such that A000203(2*n) divides 2*n*A045917(n).
 * https://oeis.org/A245629
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search over m >= 1; a term iff A000203(2m) divides
 *            2m*A045917(m). A045917(m) for every m <= M is computed at once
 *            by squaring the indicator of the odd primes with an FFT
 *            (Goldbach counts); sigma comes from an smallest-prime-factor
 *            sieve. M doubles when more terms are needed
 * Range:     u8 n <= 4, u16 n <= 24, u32 n <= 48, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 48 terms through n = 48 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

static uint64_t *A245629_found = NULL;
static size_t A245629_cnt = 0, A245629_cap = 0;
static uint64_t A245629_next = 1;

static uint64_t A245629_M = 0;        /* G and spf valid for m <= M */
static uint32_t *A245629_G = NULL;    /* G[m] = A045917(m) */
static uint32_t *A245629_spf = NULL;  /* smallest prime factor up to 2M */

static void A245629_fft(double *re, double *im, size_t N,
                        const double *cs, const double *sn, bool inv)
{
    size_t i, j, len, k;
    for (i = 1, j = 0; i < N; i++) {
        size_t bit = N >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) {
            double t = re[i]; re[i] = re[j]; re[j] = t;
            t = im[i]; im[i] = im[j]; im[j] = t;
        }
    }
    for (len = 2; len <= N; len <<= 1) {
        size_t half = len >> 1, step = N / len;
        for (i = 0; i < N; i += len) {
            for (k = 0; k < half; k++) {
                double wr = cs[k * step];
                double wi = inv ? sn[k * step] : -sn[k * step];
                double ur = re[i + k], ui = im[i + k];
                double xr = re[i + k + half], xi = im[i + k + half];
                double vr = xr * wr - xi * wi;
                double vi = xr * wi + xi * wr;
                re[i + k] = ur + vr;  im[i + k] = ui + vi;
                re[i + k + half] = ur - vr;  im[i + k + half] = ui - vi;
            }
        }
    }
}

static void A245629_build(uint64_t M)
{
    uint64_t L = 2 * M, i, j;
    free(A245629_spf);
    free(A245629_G);
    A245629_spf = (uint32_t *)calloc((size_t)(L + 1), sizeof(uint32_t));
    A245629_G = (uint32_t *)calloc((size_t)(M + 1), sizeof(uint32_t));
    if (!A245629_spf || !A245629_G) exit(EXIT_FAILURE);
    for (i = 2; i <= L; i++)
        if (A245629_spf[i] == 0)
            for (j = i; j <= L; j += i)
                if (A245629_spf[j] == 0) A245629_spf[j] = (uint32_t)i;

    size_t N = 1;
    while (N < 2 * M) N <<= 1;
    double *re = (double *)calloc(N, sizeof(double));
    double *im = (double *)calloc(N, sizeof(double));
    double *cs = (double *)malloc((N / 2 + 1) * sizeof(double));
    double *sn = (double *)malloc((N / 2 + 1) * sizeof(double));
    if (!re || !im || !cs || !sn) exit(EXIT_FAILURE);
    const double PI = 3.14159265358979323846264338327950288;
    for (i = 0; i <= N / 2; i++) {
        double ang = 2.0 * PI * (double)i / (double)N;
        cs[i] = cos(ang);
        sn[i] = sin(ang);
    }
    /* index i represents odd number 2i+1 */
    for (i = 1; i < M; i++) {
        uint64_t p = 2 * i + 1;
        if (p <= L && A245629_spf[p] == p) re[i] = 1.0;
    }
    A245629_fft(re, im, N, cs, sn, false);
    for (i = 0; i < N; i++) {
        double a = re[i], b = im[i];
        re[i] = a * a - b * b;
        im[i] = 2.0 * a * b;
    }
    A245629_fft(re, im, N, cs, sn, true);
    A245629_G[1] = 0;
    if (M >= 2) A245629_G[2] = 1;  /* 4 = 2 + 2 */
    for (i = 3; i <= M; i++) {
        /* ordered pairs of odd primes p+q = 2i  <->  index sum i-1 */
        uint64_t c = (uint64_t)(re[i - 1] / (double)N + 0.5);
        uint64_t d = ((i & 1) && A245629_spf[i] == i) ? 1 : 0;
        A245629_G[i] = (uint32_t)((c + d) / 2);
    }
    free(re); free(im); free(cs); free(sn);
    A245629_M = M;
}

static uint64_t A245629_sigma(uint64_t x)
{
    uint64_t r = 1;
    while (x > 1) {
        uint64_t p = A245629_spf[x], t = 1, pw = 1;
        while (x % p == 0) { x /= p; pw *= p; t += pw; }
        r *= t;
    }
    return r;
}

seq_t a(idx_t n)
{
    while (A245629_cnt < (size_t)n) {
        uint64_t m = A245629_next;
        if (m > A245629_M) {
            uint64_t M = A245629_M ? A245629_M * 2 : ((uint64_t)1 << 16);
            while (M < m) M *= 2;
            A245629_build(M);
        }
        A245629_next++;
        uint64_t s = A245629_sigma(2 * m);
        uint64_t v = 2 * m * (uint64_t)A245629_G[m];
        if (v % s == 0) {
            if (A245629_cnt == A245629_cap) {
                A245629_cap = A245629_cap ? A245629_cap * 2 : 64;
                A245629_found = (uint64_t *)realloc(A245629_found,
                                    A245629_cap * sizeof(uint64_t));
                if (!A245629_found) exit(EXIT_FAILURE);
            }
            A245629_found[A245629_cnt++] = m;
        }
    }
    return (seq_t)A245629_found[n - 1];
}
