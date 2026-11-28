/*
 * A138386  The initial values of the m-th row of table T of A137918 as m
 *          tends to infinity.
 * https://oeis.org/A138386
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 1; a(n) = [x^n] Euler transform of b(k) = A001429(k+3),
 *            i.e. Prod_{k>=1} 1/(1-x^k)^b(k), where A001429(N) (connected
 *            unicyclic graphs on N nodes) is computed by Polya counting:
 *            cycles of length k >= 3 decorated with rooted trees (A000081),
 *            up to dihedral symmetry
 * Range:     u8 n <= 4, u16 n <= 9, u32 n <= 18, u64 n <= 24, u128 n <= 24,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 24 (2026-11-21)
 * Helpers:   gcd, mem, totient
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"
#include "../utils/gcd.h"
#include "../utils/totient.h"

seq_t a(idx_t n)
{
    long long M = (long long)n + 3;
    long long W = M + 1;
    long long m, i, j, N, k, d;
    seq_t *r = mem_new(seq_t, W);
    seq_t *s = mem_new(seq_t, W);
    seq_t *P = mem_new(seq_t, W * W);
    seq_t *U = mem_new(seq_t, W);
    seq_t *e = mem_new(seq_t, (long long)n + 1);
    seq_t *c = mem_new(seq_t, (long long)n + 2);
    seq_t res;

    /* rooted trees A000081 */
    r[1] = 1;
    for (i = 1; i < M; i++) {
        seq_t sum = 0;
        s[i] = 0;
        for (d = 1; d <= i; d++)
            if (i % d == 0) s[i] += (seq_t)d * r[d];
        for (k = 1; k <= i; k++) sum += s[k] * r[i - k + 1];
        r[i + 1] = sum / (seq_t)i;
    }

    /* P[m][j] = [x^j] r(x)^m */
    P[0] = 1;
    for (m = 1; m <= M; m++) {
        for (j = m; j <= M; j++) {
            seq_t sum = 0;
            for (i = 1; i <= j - (m - 1); i++)
                sum += r[i] * P[(m - 1) * W + (j - i)];
            P[m * W + j] = sum;
        }
    }

    /* unicyclic graphs U[N] */
    for (N = 3; N <= M; N++) {
        seq_t tot = 0;
        for (k = 3; k <= N; k++) {
            seq_t ns = 0, neck, cnt;
            for (d = 1; d <= k; d++) {
                if (k % d == 0 && N % d == 0)
                    ns += totient((idx_t)d) * P[(k / d) * W + N / d];
            }
            neck = ns / (seq_t)k;
            if (k & 1) {
                long long b = (k - 1) / 2;
                seq_t R = 0;
                for (i = 1; i <= N; i++) {
                    long long t = N - i;
                    if ((t & 1) == 0) R += r[i] * P[b * W + t / 2];
                }
                cnt = (neck + R) / 2;
            } else {
                long long b = (k - 2) / 2;
                seq_t A = 0, B = 0;
                for (i = 2; i <= N; i++) {
                    long long t = N - i;
                    if ((t & 1) == 0) A += P[2 * W + i] * P[b * W + t / 2];
                }
                if ((N & 1) == 0) B = P[(k / 2) * W + N / 2];
                cnt = (neck * 2 + A + B) / 4;
            }
            tot += cnt;
        }
        U[N] = tot;
    }

    /* Euler transform of b(k) = U[k+3] */
    e[0] = 1;
    for (k = 1; k <= (long long)n; k++) {
        seq_t b = U[k + 3];
        long long jm = (long long)n / k;
        long long t;
        c[0] = 1;
        for (j = 1; j <= jm; j++) {
            seq_t jj = (seq_t)j;
            seq_t g = gcd(c[j - 1], jj);
            c[j] = (c[j - 1] / g) * ((b + (seq_t)(j - 1)) / (jj / g));
        }
        for (t = (long long)n; t >= k; t--) {
            seq_t sum = e[t];
            for (j = 1; j * k <= t; j++) sum += c[j] * e[t - j * k];
            e[t] = sum;
        }
    }
    res = e[n];

    mem_free(r);
    mem_free(s);
    mem_free(P);
    mem_free(U);
    mem_free(e);
    mem_free(c);
    return res;
}
