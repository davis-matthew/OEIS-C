/*
 * A176901  Number of 3 X n semireduced Latin rectangles, that is, having
 *          exactly n fixed points in the first two rows.
 * https://oeis.org/A176901
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..floor(n/2)} binomial(n,k)*F_k*F_(n-k)*u_(n-2k),
 *            F_k = A087981(k), u = A000179
 * Range:     u8 n <= 4, u16 n <= 5, u32 n <= 8, u64 n <= 13, u128 n <= 19,
 *            big any n
 * Validated: partial, pass, 17 terms through n = 19 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t i, k;
    seq_t *F = mem_new(seq_t, n + 5);
    seq_t *u = mem_new(seq_t, n + 5);
    seq_t pos = 0, neg = 0, c = 1;

    /* F_k = A087981(k): F0=1, F1=0, F(k+1) = k*(F(k)+2*F(k-1)) */
    F[0] = 1;
    F[1] = 0;
    for (i = 1; i < n; i++)
        F[i + 1] = (seq_t)i * (F[i] + (seq_t)2 * F[i - 1]);

    /* u_k = A000179(k) for k != 1 (u_1 = -1 handled separately) */
    u[0] = 1;
    u[1] = 0;
    u[2] = 0;
    u[3] = 1;
    u[4] = 2;
    for (i = 5; i <= n; i++) {
        seq_t N = (seq_t)i;
        seq_t t = N * u[i - 2];
        if (i % 2 == 0) t -= 4; else t += 4;
        t /= (seq_t)(i - 2);
        u[i] = N * u[i - 1] + t;
    }

    for (k = 0; k <= n / 2; k++) {
        idx_t m = n - 2 * k;
        seq_t base = c * F[k] * F[n - k];
        if (m == 1) neg += base;
        else pos += base * u[m];
        c = c * (seq_t)(n - k) / (seq_t)(k + 1);
    }

    pos -= neg;
    mem_free(F);
    mem_free(u);
    return pos;
}
