/*
 * A058855  Number of 6-bead necklaces where each bead is an unlabeled rooted
 *          tree, by total number of nodes.
 * https://oeis.org/A058855
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = [x^n] (1/12)*(B(x)^6 + 2*B(x^6) + 3*B(x)^2*B(x^2)^2 +
 *            2*B(x^3)^2 + 4*B(x^2)^3), where B(x) = 1 + Sum_{k>=1} A000081(k)
 *            x^k (cycle index of D_12 applied to A000081 g.f.)
 * Range:     u8 n <= 3, u16 n <= 9, u32 n <= 20, u64 n <= 27, u128 n <= 27,
 *            big any n
 * Validated: partial, pass, 28 terms through n = 27 (2026-11-21)
 * Helpers:   gcd_u64, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/gcd_u64.h"
#include "../utils/mem.h"

#define A81_MAX 32768

static seq_t A81_T[A81_MAX + 2];
static seq_t A81_P[A81_MAX + 2];
static seq_t A81_M[A81_MAX + 2];
static idx_t A81_cap = 0;

static void a81_build(idx_t N)
{
    idx_t L = N;
    seq_t *P = A81_P;
    seq_t *M = A81_M;
    seq_t *T = A81_T;
    idx_t i, k, m, j;

    for (i = 0; i <= L; i++) { P[i] = 0; M[i] = 0; }
    for (i = 0; i <= N + 1; i++) T[i] = 0;
    P[0] = 1;
    T[0] = 0;
    T[1] = 1;

    for (k = 1; k < N; k++) {
        seq_t c = T[k];
        idx_t J = (L - 1) / k;
        M[0] = 1;
        for (j = 1; j <= J; j++) {
            unsigned long long r = (unsigned long long)(M[j - 1] % (seq_t)j);
            unsigned long long g = gcd_u64(r, (unsigned long long)j);
            seq_t x = M[j - 1] / (seq_t)g;
            seq_t y = (c + (seq_t)(j - 1)) / (seq_t)((unsigned long long)j / g);
            M[j] = x * y;
        }
        for (m = L - 1; m >= k; m--) {
            seq_t sum = P[m];
            idx_t r = m - k;
            for (j = 1;; j++) {
                sum += M[j] * P[r];
                if (r < k) break;
                r -= k;
            }
            P[m] = sum;
        }
        T[k + 1] = P[k];
    }
}

static seq_t A000081_a(idx_t n)
{
    if (n == 0) return 0;
    if (n > A81_MAX) n = A81_MAX;
    if (n > A81_cap) {
        idx_t nc = A81_cap + A81_cap / 2;
        if (nc < n) nc = n;
        if (nc < 16) nc = 16;
        if (nc > A81_MAX) nc = A81_MAX;
        a81_build(nc);
        A81_cap = nc;
    }
    return A81_T[n];
}

/* truncated polynomial product, coefficients 0..n */
static seq_t *a58855_mul(const seq_t *p, const seq_t *q, idx_t n)
{
    seq_t *r = mem_new(seq_t, n + 1);
    idx_t i, j;
    for (i = 0; i <= n; i++) {
        for (j = 0; j + i <= n; j++) {
            r[i + j] += p[i] * q[j];
        }
    }
    return r;
}

seq_t a(idx_t n)
{
    idx_t i;
    seq_t *B = mem_new(seq_t, n + 1);
    seq_t *B2 = mem_new(seq_t, n + 1);
    seq_t *B3 = mem_new(seq_t, n + 1);
    B[0] = 1;
    for (i = 1; i <= n; i++) B[i] = A000081_a(i);
    for (i = 0; i <= n; i++) {
        B2[i] = (i % 2 == 0) ? B[i / 2] : (seq_t)0;
        B3[i] = (i % 3 == 0) ? B[i / 3] : (seq_t)0;
    }
    seq_t *Bsq = a58855_mul(B, B, n);
    seq_t *B3c = a58855_mul(Bsq, B, n);
    seq_t *B6p = a58855_mul(B3c, B3c, n);
    seq_t *B2sq = a58855_mul(B2, B2, n);
    seq_t *B2c = a58855_mul(B2sq, B2, n);
    seq_t *B3sq = a58855_mul(B3, B3, n);
    seq_t *X = a58855_mul(Bsq, B2sq, n);

    seq_t t6 = (n % 6 == 0) ? B[n / 6] : (seq_t)0;
    seq_t total = B6p[n] + (seq_t)2 * t6 + (seq_t)3 * X[n]
                + (seq_t)2 * B3sq[n] + (seq_t)4 * B2c[n];
    total = total / 12;

    mem_free(B); mem_free(B2); mem_free(B3);
    mem_free(Bsq); mem_free(B3c); mem_free(B6p);
    mem_free(B2sq); mem_free(B2c); mem_free(B3sq); mem_free(X);
    return total;
}
