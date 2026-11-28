/*
 * A034623  Theta series of extremal 3-modular even lattice in dimension 26.
 * https://oeis.org/A034623
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = [x^n] ( t(x)^13 - 78*t(x)^7*d(x) ) = Sum_{i=0..n} c7(i) *
 *            (c6(n-i) - 78*d(n-i)), where t = g.f. of A004016 (t_0 = 1, t_m =
 *            6*Sum_{e|m} Kronecker(-3,e)), t^2 = 1 + 12*Sum_{m>=1} (sigma(m)
 *            - 3*sigma(m/3)) x^m, c6 = coefficients of t^6 = (t^2*t)^2, c7 =
 *            coefficients of t^7 = t^6*t, d = g.f. o...
 * Range:     u8 n <= 2, u16 n <= 3, u32 n <= 8, u64 n <= 52, u128 n <= 2128,
 *            big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static __int128 *A_T7 = NULL;   /* coefficients of t^7 */
static __int128 *A_U = NULL;    /* coefficients of t^6 - 78*d */
static idx_t A_len = 0;

static void A_build(idx_t L) {
    idx_t m, j;
    long long *t = (long long *)calloc((size_t)L, sizeof(long long));
    long long *sg = (long long *)calloc((size_t)L, sizeof(long long));
    long long *t2 = (long long *)calloc((size_t)L, sizeof(long long));
    long long *t3 = (long long *)calloc((size_t)L, sizeof(long long));
    long long *h = (long long *)calloc((size_t)L, sizeof(long long));
    long long *d = (long long *)calloc((size_t)L, sizeof(long long));
    __int128 *t6 = (__int128 *)calloc((size_t)L, sizeof(__int128));
    __int128 *t7 = (__int128 *)malloc((size_t)L * sizeof(__int128));
    __int128 *u = (__int128 *)malloc((size_t)L * sizeof(__int128));

    /* t and sigma by divisor sieve */
    for (j = 1; j < L; j++) {
        long long c = (j % 3 == 1) ? 1 : ((j % 3 == 2) ? -1 : 0);
        for (m = j; m < L; m += j) {
            t[m] += c;
            sg[m] += (long long)j;
        }
    }
    t[0] = 1;
    for (m = 1; m < L; m++) t[m] *= 6;

    /* t^2 closed form */
    t2[0] = 1;
    for (m = 1; m < L; m++) {
        long long v = sg[m];
        if (m % 3 == 0) v -= 3 * sg[m / 3];
        t2[m] = 12 * v;
    }

    /* t^3 = t * t^2 */
    for (j = 0; j < L; j++) {
        long long tj = t[j];
        if (tj == 0) continue;
        for (m = j; m < L; m++) t3[m] += tj * t2[m - j];
    }

    /* t^6 = (t^3)^2 */
    for (m = 0; m < L; m++) {
        __int128 s = 0;
        idx_t i;
        for (i = 0; 2 * i < m; i++) s += (__int128)t3[i] * (__int128)t3[m - i];
        s *= 2;
        if (m % 2 == 0) s += (__int128)t3[m / 2] * (__int128)t3[m / 2];
        t6[m] = s;
    }

    /* t^7 = t * t^6 */
    for (m = 0; m < L; m++) t7[m] = 0;
    for (j = 0; j < L; j++) {
        long long tj = t[j];
        if (tj == 0) continue;
        for (m = j; m < L; m++) t7[m] += (__int128)tj * t6[m - j];
    }

    /* h = P(x)^3 P(x^3)^3 */
    for (j = 0; j * (j + 1) / 2 < L; j++) {
        idx_t tj = j * (j + 1) / 2;
        idx_t k;
        for (k = 0; tj + 3 * (k * (k + 1) / 2) < L; k++) {
            idx_t p = tj + 3 * (k * (k + 1) / 2);
            long long v = (long long)(2 * j + 1) * (long long)(2 * k + 1);
            if ((j + k) & 1) h[p] -= v;
            else h[p] += v;
        }
    }
    /* d(m) = [x^(m-1)] h^2 */
    d[0] = 0;
    for (m = 1; m < L; m++) {
        idx_t q = m - 1, i;
        __int128 s = 0;
        for (i = 0; 2 * i < q; i++) s += (__int128)h[i] * (__int128)h[q - i];
        s *= 2;
        if (q % 2 == 0) s += (__int128)h[q / 2] * (__int128)h[q / 2];
        d[m] = (long long)s;
    }

    for (m = 0; m < L; m++) u[m] = t6[m] - (__int128)78 * (__int128)d[m];

    free(t); free(sg); free(t2); free(t3); free(h); free(d); free(t6);
    if (A_T7 != NULL) free(A_T7);
    if (A_U != NULL) free(A_U);
    A_T7 = t7;
    A_U = u;
    A_len = L;
}

static seq_t A_to_seq(__int128 v) {
    int neg = v < 0;
    unsigned __int128 mg = neg ? (unsigned __int128)0 - (unsigned __int128)v : (unsigned __int128)v;
    unsigned long long hi = (unsigned long long)(mg >> 64);
    unsigned long long lo = (unsigned long long)mg;
    seq_t s = (seq_t)hi;
    int r;
    for (r = 0; r < 4; r++) s *= (seq_t)65536;
    s += (seq_t)lo;
    if (neg) {
        seq_t z = 0;
        z -= s;
        return z;
    }
    return s;
}

seq_t a(idx_t n) {
    if (A_len <= n) A_build(n + 1 + n / 8 + 64);
    seq_t s = 0;
    idx_t i;
    for (i = 0; i <= n; i++) {
        __int128 x = A_T7[i], y = A_U[n - i];
        if (x == 0 || y == 0) continue;
        s += A_to_seq(x) * A_to_seq(y);
    }
    return s;
}
