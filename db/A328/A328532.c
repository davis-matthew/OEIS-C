/*
 * A328532  G.f. = Phi^5*F, where Phi = g.f. for A028930, F = g.f. for
 *          A028959.
 * https://oeis.org/A328532
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   G.f. = Phi^5*F, Phi = sum_{x,y} q^(2x^2+xy+3y^2) (A028930), F =
 *            sum_{x,y} q^(x^2+xy+6y^2) (A028959); computed by power-series
 *            multiplication truncated at degree n
 * Range:     u8 n <= 5, u16 n <= 17, u32 n <= 35, u64 n <= 35, u128 n <= 35,
 *            big any n
 * Validated: partial, pass, 36 terms through n = 35 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static void conv_trunc(const seq_t *p, const seq_t *q, seq_t *out, long long N)
{
    for (long long i = 0; i <= N; i++) {
        seq_t s = 0;
        for (long long j = 0; j <= i; j++)
            s += p[j] * q[i - j];
        out[i] = s;
    }
}

seq_t a(idx_t n)
{
    long long N = (long long)n;
    long long R = 0;
    while ((R + 1) * (R + 1) <= N) R++;
    R += 1;

    seq_t *P = mem_new(seq_t, N + 1);
    seq_t *F = mem_new(seq_t, N + 1);
    seq_t *T = mem_new(seq_t, N + 1);
    seq_t *U = mem_new(seq_t, N + 1);

    for (long long x = -R; x <= R; x++)
        for (long long y = -R; y <= R; y++) {
            long long v = 2 * x * x + x * y + 3 * y * y;
            if (v <= N) P[v]++;
        }

    for (long long y = -R; y <= R; y++)
        for (long long x = -2 * R; x <= 2 * R; x++) {
            long long v = x * x + x * y + 6 * y * y;
            if (v <= N) F[v]++;
        }

    conv_trunc(P, P, T, N);   /* P^2 */
    conv_trunc(T, T, U, N);   /* P^4 */
    conv_trunc(U, P, T, N);   /* P^5 */
    conv_trunc(T, F, U, N);   /* P^5 * F */

    seq_t res = U[N];
    mem_free(P);
    mem_free(F);
    mem_free(T);
    mem_free(U);
    return res;
}
