/*
 * A188431  The number of n-full sets, F(n).
 * https://oeis.org/A188431
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   G.f. 1 = Sum_{n>=0} a(n)*x^n / Product_{k=1..n+1} (1+x^k),
 *            equivalently * Sum_{s>=0} a(s)*x^s*Product_{j>=s+2}(1+x^j) =
 *            Product_{j>=1}(1+x^j). * Horner form: P_1 = a(0), P_{k+1} =
 *            (1+x^(k+1))*P_k + a(k)*x^k, and * a(n) = A000009(n) - [x^n] P_n,
 *            * where A000009 (distinct partitions) comes from Eul...
 * Range:     u8 n <= 48, u16 n <= 103, u32 n <= 274, u64 n <= 852,
 *            u128 n <= 2930, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

/* sign of x^n in Product(1-x^(2m)): +1, -1, or 0 */
static int a188431_e2(idx_t n)
{
    idx_t m, j;
    if (n & 1) return 0;
    m = n / 2;
    for (j = 0;; j++) {
        idx_t g1 = (j == 0) ? 0 : j * (3 * j - 1) / 2;
        idx_t g2 = j * (3 * j + 1) / 2;
        if (g1 > m) break;
        if (g1 == m || g2 == m) return (j & 1) ? -1 : 1;
    }
    return 0;
}

/* SHARED_HELPER: number of partitions into distinct parts, table 0..N */
static void a188431_distinct_parts(seq_t *D, size_t N)
{
    size_t i;
    for (i = 0; i <= N; i++) {
        seq_t pos = 0, neg = 0;
        size_t k;
        int e = a188431_e2((idx_t)i);
        if (e > 0) pos += 1;
        else if (e < 0) neg += 1;
        for (k = 1;; k++) {
            size_t g1 = k * (3 * k - 1) / 2;
            size_t g2 = k * (3 * k + 1) / 2;
            if (g1 > i) break;
            if (k & 1) {
                pos += D[i - g1];
                if (g2 <= i) pos += D[i - g2];
            } else {
                neg += D[i - g1];
                if (g2 <= i) neg += D[i - g2];
            }
        }
        D[i] = pos - neg;
    }
}

static seq_t *a188431_vals = NULL;
static size_t a188431_have = 0; /* number of valid terms */

static void a188431_compute(size_t N)
{
    seq_t *D = mem_new(seq_t, N + 1);
    seq_t *P = mem_new(seq_t, N + 1);
    seq_t *R = mem_new(seq_t, N + 1);
    size_t k, m;

    a188431_distinct_parts(D, N);
    for (k = 0; k <= N; k++) {
        R[k] = D[k] - P[k];
        if (k == N) break;
        /* P <- (1 + x^(k+1)) * P, truncated at degree N */
        {
            size_t s = k + 1;
            for (m = N; m >= s; m--) {
                P[m] += P[m - s];
            }
        }
        P[k] += R[k];
    }
    mem_free(D);
    mem_free(P);
    if (a188431_vals != NULL) mem_free(a188431_vals);
    a188431_vals = R;
    a188431_have = N + 1;
}

seq_t a(idx_t n)
{
    if (a188431_vals == NULL || (size_t)n >= a188431_have) {
        size_t target = (size_t)n;
        size_t grow = a188431_have + a188431_have / 2;
        if (target < grow) target = grow;
        if (target < 64) target = 64;
        a188431_compute(target);
    }
    return a188431_vals[(size_t)n];
}
