/*
 * A318497  Numerators of the sequence whose Dirichlet convolution with itself
 *          yields A061389, number of (1+phi)-divisors of n.
 * https://oeis.org/A318497
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, frac
 * Formula:   a(n) = numerator of f(n); f multiplicative with f(1)=1, f(p^e) =
 *            g(e), g(0)=1, g(e) = (1/2)*((phi(e)+1) - Sum_{0<i<e}
 *            g(i)*g(e-i)) (Dirichlet square root of A061389)
 * Range:     i8 n <= 255, i16 n <= 8191, i32 n <= 65537, i64 n <= 65537,
 *            i128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   mem, totient_u64_to_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"
#include "../utils/totient_u64_to_seq.h"

/* fractions num / 2^k */
static void A318497_g(int e, seq_t *num, int *ke)
{
    num[0] = (seq_t)1; ke[0] = 0;
    for (int m = 1; m <= e; ++m)
    {
        int K = 0;
        for (int i = 1; i < m; ++i)
        {
            int t = ke[i] + ke[m - i];
            if (t > K) K = t;
        }
        seq_t S = (seq_t)0;
        for (int i = 1; i < m; ++i)
        {
            int t = ke[i] + ke[m - i];
            S += (num[i] * num[m - i]) * (((seq_t)1) << (K - t));
        }
        seq_t b = totient_u64_to_seq((uint64_t)m) + (seq_t)1;
        seq_t v = b * (((seq_t)1) << K) - S;
        int k = K + 1;
        while (k > 0 && v != (seq_t)0 && (v % 2) == (seq_t)0)
        {
            v /= 2;
            --k;
        }
        num[m] = v; ke[m] = k;
    }
}

seq_t a(idx_t n)
{
    uint64_t val = (uint64_t)n;
    if (val <= 1) return (seq_t)1;
    seq_t *num = mem_new(seq_t, 70);
    int ke[70];
    seq_t N = (seq_t)1;
    int K = 0;
    for (uint64_t p = 2; p * p <= val || val > 1; ++p)
    {
        if (p * p > val) p = val;
        if (val % p == 0)
        {
            int e = 0;
            while (val % p == 0) { val /= p; ++e; }
            A318497_g(e, num, ke);
            N *= num[e];
            K += ke[e];
        }
    }
    while (K > 0 && N != (seq_t)0 && (N % 2) == (seq_t)0)
    {
        N /= 2;
        --K;
    }
    mem_free(num);
    return N;
}
