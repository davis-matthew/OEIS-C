/*
 * A058756  G.f. is (1-S)/(1+S), where S = g.f. for A000084.
 * https://oeis.org/A058756
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   G.f. (1-S)/(1+S), S = Sum_{k>=1} A000084(k) x^k; equivalently
 *            a(0) = 1, a(n) = -s(n) - Sum_{k=1..n} s(k)*a(n-k), where s =
 *            A000084
 * Range:     i8 n <= 7, i16 n <= 12, i32 n <= 21, i64 n <= 27, i128 n <= 27,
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

static seq_t A000084_small(idx_t n)
{
    seq_t P[130];
    seq_t C[130];
    idx_t i, k, j, m;
    for (i = 0; i <= n; i++)
        P[i] = 0;
    P[0] = 1;
    for (k = 1; k <= n; k++) {
        seq_t b = (k == 1) ? (seq_t)1 : P[k];
        idx_t J = n / k;
        C[0] = 1;
        for (j = 1; j <= J; j++) {
            unsigned long long r = (unsigned long long)(C[j - 1] % (seq_t)j);
            unsigned long long g = gcd_u64(r, (unsigned long long)j);
            seq_t num = b + (seq_t)(j - 1);
            C[j] = (C[j - 1] / (seq_t)g) * (num / (seq_t)(j / g));
        }
        for (m = n; m >= k; m--) {
            seq_t add = 0;
            for (j = 1; j * k <= m; j++)
                add += C[j] * P[m - j * k];
            P[m] += add;
        }
    }
    return P[n];
}

#define A84_MAXN 30000

static seq_t A000084_A[A84_MAXN + 1];
static seq_t A000084_B[A84_MAXN + 1];
static seq_t A000084_D[A84_MAXN + 1];
static idx_t A000084_top = 0;

static seq_t A000084_big(idx_t n)
{
    if (A000084_top == 0) {
        A000084_A[0] = 1;
        A000084_A[1] = 1;
        A000084_B[1] = 1;
        A000084_D[1] = 1;
        A000084_top = 1;
    }
    while (A000084_top < n) {
        idx_t m = A000084_top + 1;
        seq_t s = 0;
        seq_t t;
        idx_t q, k;
        for (q = 1; q <= m / 2; q++)
            if (m % q == 0)
                s += A000084_B[q] * (seq_t)q;
        t = s;
        for (k = 1; k < m; k++)
            t += A000084_D[k] * A000084_A[m - k];
        A000084_A[m] = t * 2 / (seq_t)m;
        A000084_B[m] = A000084_A[m] / 2;
        A000084_D[m] = s + A000084_B[m] * (seq_t)m;
        A000084_top = m;
    }
    return A000084_A[n];
}

static seq_t A000084_a(idx_t n)
{
    seq_t x = 1;
    int w = 0;
    while (w < 300 && x != 0) {
        x = x * 2;
        w++;
    }
    if (n == 0)
        return 1;
    if (w < 300) {
        if (n > (idx_t)w || n > 128)
            return 0;
        return A000084_small(n);
    }
    return A000084_big(n);
}

static seq_t *g_S = NULL;
static seq_t *g_R = NULL;
static idx_t g_cap = 0;
static idx_t g_top = 0;

seq_t a(idx_t n)
{
    if (n >= g_cap || g_R == NULL) {
        idx_t ncap = g_cap ? g_cap : 64;
        idx_t i;
        while (ncap <= n)
            ncap *= 2;
        seq_t *nS = mem_new(seq_t, ncap + 1);
        seq_t *nR = mem_new(seq_t, ncap + 1);
        if (g_R != NULL) {
            for (i = 0; i <= g_top; i++) {
                nS[i] = g_S[i];
                nR[i] = g_R[i];
            }
            mem_free(g_S);
            mem_free(g_R);
        } else {
            nS[0] = 0;
            nR[0] = 1;
            g_top = 0;
        }
        g_S = nS;
        g_R = nR;
        g_cap = ncap;
    }
    while (g_top < n) {
        idx_t m = g_top + 1;
        idx_t k;
        seq_t sm = A000084_a(m);
        seq_t acc = sm;
        g_S[m] = sm;
        for (k = 1; k <= m; k++)
            acc += g_S[k] * g_R[m - k];
        g_R[m] = -acc;
        g_top = m;
    }
    return g_R[n];
}
