/*
 * A396914  Expansion of e.g.f. cosh( 1 / (2 - exp(x)) - 1 ).
 * https://oeis.org/A396914
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, changed
 * Formula:   a(n) = Sum_{k=0..n} Stirling2(n,k) * A088312(k), where
 *            A088312(k) = k! [x^k] cosh(x/(1-x)), computed by
 *            C(m+1)=2m*C(m)-m(m-1)*C(m-1)+S(m),
 *            S(m+1)=2m*S(m)-m(m-1)*S(m-1)+C(m), C(0)=1, S(0)=0
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 10, u64 n <= 17, u128 n <= 29,
 *            big any n
 * Validated: full, pass, 420 terms through n = 419 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

static seq_t A396914_a_impl(idx_t n)
{
    idx_t N = n;
    seq_t *C = mem_new(seq_t, N + 2);
    seq_t *S = mem_new(seq_t, N + 2);
    seq_t *T = mem_new(seq_t, N + 2);
    C[0] = (seq_t)1;
    S[0] = (seq_t)0;
    for (idx_t m = 0; m < N; ++m)
    {
        seq_t two_m = (seq_t)2 * (seq_t)m;
        seq_t mm = (seq_t)m * ((seq_t)m - (seq_t)1);
        if (m == 0)
        {
            C[1] = S[0];
            S[1] = C[0];
        }
        else
        {
            C[m + 1] = two_m * C[m] + S[m] - mm * C[m - 1];
            S[m + 1] = two_m * S[m] + C[m] - mm * S[m - 1];
        }
    }
    /* T = row of Stirling numbers of the second kind */
    T[0] = (seq_t)1;
    for (idx_t i = 1; i <= N; ++i)
    {
        for (idx_t k = i; k >= 1; --k)
        {
            T[k] = (seq_t)k * T[k] + T[k - 1];
        }
        T[0] = (seq_t)0;
    }
    seq_t res = (seq_t)0;
    for (idx_t k = 0; k <= N; ++k)
        res += T[k] * C[k];
    mem_free(C);
    mem_free(S);
    mem_free(T);
    return res;
}

seq_t a(idx_t n)
{
    return A396914_a_impl(n);
}
