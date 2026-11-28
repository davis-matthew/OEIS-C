/*
 * A214568  Triangle read by rows: T(n,k) is the number of rooted trees t with
 *          n vertices yielding k distinct rooted trees with n+1 vertices when
 *          a pendant edge is added to a vertex of t (1 <= k <= n).
 * https://oeis.org/A214568
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(x,y) = x*y*Prod_{p>=1} Prod_{k=1..p} (1 +
 *            x^p*y^k/(1-x^p))^T(p,k), computed incrementally by rows; a(m) is
 *            the flattened triangle (row n has n entries)
 * Range:     u8 n <= 62, u16 n <= 147, u32 n <= 398, u64 n <= 990,
 *            u128 n <= 990, big any n
 * Validated: full, pass, 990 terms through n = 990 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

#define A214568_MAXN 64

static seq_t A214568_T[A214568_MAXN + 1][A214568_MAXN + 1];
static seq_t A214568_F[A214568_MAXN + 1][A214568_MAXN + 1];
static int A214568_built = 0;

static long long A214568_sgcd(long long x, long long y)
{
    while (y) { long long t = x % y; x = y; y = t; }
    return x;
}

/* C(a,j) for j=0..J, exact without overflowing beyond the result */
static void A214568_binom_row(seq_t a, int J, seq_t *out)
{
    int i;
    out[0] = 1;
    for (i = 0; i < J; i++) {
        seq_t r = out[i];
        seq_t top = a - (seq_t)i;
        if (a < (seq_t)i || r == 0) { out[i + 1] = 0; continue; }
        {
            long long d = i + 1;
            long long g1 = A214568_sgcd((long long)(top % (seq_t)d), d);
            long long dd = d / g1;
            top = top / (seq_t)g1;
            r = r / (seq_t)dd;
            out[i + 1] = r * top;
        }
    }
}

static void A214568_build(int N)
{
    static seq_t cb[A214568_MAXN + 2];
    static seq_t cq[A214568_MAXN + 2][A214568_MAXN + 2];
    int p, k, s, t, q, j, i;

    for (s = 0; s <= A214568_MAXN; s++)
        for (t = 0; t <= A214568_MAXN; t++) {
            A214568_F[s][t] = 0;
            A214568_T[s][t] = 0;
        }
    /* small binomials C(m, r) */
    for (i = 0; i <= A214568_MAXN; i++) {
        cq[i][0] = 1;
        for (j = 1; j <= A214568_MAXN; j++)
            cq[i][j] = (i == 0) ? (seq_t)0 : (cq[i - 1][j - 1] + cq[i - 1][j]);
    }
    A214568_F[0][0] = 1;
    for (p = 1; p <= N; p++) {
        for (k = 1; k <= p; k++)
            A214568_T[p][k] = A214568_F[p - 1][k - 1];
        if (p == N) break;
        for (k = 1; k <= p; k++) {
            seq_t a = A214568_T[p][k];
            int J = (N - 1) / p;
            if (a == 0) continue;
            if ((N - 1) / k < J) J = (N - 1) / k;
            if (J < 1) continue;
            A214568_binom_row(a, J, cb);
            for (s = N - 1; s >= p; s--) {
                for (t = N - 1; t >= k; t--) {
                    seq_t sum = 0;
                    for (q = 1; s - p * q >= 0; q++) {
                        for (j = 1; j <= q && j <= J; j++) {
                            int tt = t - k * j;
                            if (tt < 0) break;
                            if (cb[j] == 0) continue;
                            sum += A214568_F[s - p * q][tt] * cb[j] * cq[q - 1][j - 1];
                        }
                    }
                    A214568_F[s][t] += sum;
                }
            }
        }
    }
    A214568_built = N;
}

seq_t a(idx_t n)
{
    idx_t r = 1;
    idx_t kk;
    if (n < 1) return (seq_t)0;
    while (r * (r + 1) / 2 < n) r++;
    kk = n - r * (r - 1) / 2;
    if (r > A214568_MAXN) return (seq_t)0;
    if ((idx_t)A214568_built < r) {
        int N = (int)r;
        if (N < 46) N = 46;
        A214568_build(N);
    }
    return A214568_T[r][kk];
}
