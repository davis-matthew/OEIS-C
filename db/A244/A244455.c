/*
 * A244455  Number of unlabeled rooted trees with n nodes such that the
 *          minimal outdegree of inner nodes equals 1.
 * https://oeis.org/A244455
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000081(n) - A001678(n+1)
 * Range:     u8 n <= 8, u16 n <= 14, u32 n <= 25, u64 n <= 47, u128 n <= 88,
 *            big any n
 * Validated: full, pass, 799 terms through n = 800 (2026-11-26)
 * Helpers:   gcd_u64, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include "../utils/gcd_u64.h"
#include "../utils/mem.h"

#define A81_MAX 4096

static seq_t A81_T[A81_MAX + 2];
static seq_t A81_P[A81_MAX + 2];
static seq_t A81_M[A81_MAX + 2];
static idx_t A81_cap = 0;

static void A000081_build(idx_t N)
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
        A000081_build(nc);
        A81_cap = nc;
    }
    return A81_T[n];
}

static int A001678_fixed_width_mode(void) {
    seq_t p = 1;
    for (int i = 0; i < 200; i++) p = p * 2;
    return p == 0;
}

static seq_t *A001678_R = NULL;
static idx_t A001678_have = 0;

static void A001678_build(idx_t N) {
    seq_t *r = mem_new(seq_t, N + 1);
    if (A001678_fixed_width_mode()) {
        seq_t *F = mem_new(seq_t, N + 1);
        seq_t *C = mem_new(seq_t, N + 1);
        F[0] = 1;
        for (idx_t j = 1; j <= N; j++) {
            r[j] = F[j - 1];
            idx_t k = j - 1;
            if (k >= 1 && r[k] != 0 && N - 1 >= k) {
                seq_t rk = r[k];
                idx_t tmax = (N - 1) / k;
                C[0] = 1;
                for (idx_t t = 1; t <= tmax; t++)
                    C[t] = C[t - 1] * (rk + (seq_t)(t - 1)) / (seq_t)t;
                for (idx_t m = N - 1; m >= k; m--) {
                    seq_t s = 0;
                    for (idx_t t = 1; t * k <= m; t++)
                        s += C[t] * F[m - t * k];
                    F[m] += s;
                }
            }
        }
        mem_free(F);
        mem_free(C);
    } else {
        seq_t *e = mem_new(seq_t, N + 1);
        seq_t *c = mem_new(seq_t, N + 1);
        e[0] = 1;
        r[1] = 1;
        for (idx_t n = 1; n <= N; n++) {
            if (n >= 2) r[n] = e[n - 1] - r[n - 1];
            if (n == N) break;
            seq_t cn = 0;
            for (idx_t d = 1; d * d <= n; d++) {
                if (n % d == 0) {
                    cn += (seq_t)d * r[d];
                    idx_t q = n / d;
                    if (q != d) cn += (seq_t)q * r[q];
                }
            }
            c[n] = cn;
            seq_t s = 0;
            for (idx_t k = 1; k <= n; k++)
                s += c[k] * e[n - k];
            e[n] = s / (seq_t)n;
        }
        mem_free(e);
        mem_free(c);
    }
    if (A001678_R) mem_free(A001678_R);
    A001678_R = r;
    A001678_have = N;
}

static seq_t A001678_a(idx_t n) {
    if (n <= 1) return 0;
    if (n == 2) return 1;
    idx_t need = n - 1;
    if (need > A001678_have) {
        idx_t N = need;
        if (N < 2 * A001678_have) N = 2 * A001678_have;
        if (N < 64) N = 64;
        A001678_build(N);
    }
    return A001678_R[need];
}

seq_t a(idx_t n)
{
    return A000081_a(n) - A001678_a(n + 1);
}
