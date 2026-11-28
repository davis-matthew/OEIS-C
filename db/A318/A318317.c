/*
 * A318317  Numerators of rational valued sequence whose Dirichlet convolution
 *          with itself yields A173557.
 * https://oeis.org/A318317
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, frac
 * Formula:   a(n) = numerator of f(n), f multiplicative with f(p^k) =
 *            (1/2)*((p-1) - Sum_{i=1..k-1} f(p^i)*f(p^(k-i))), f(1)=1
 *            (Dirichlet square root of A173557)
 * Range:     i8 n <= 63, i16 n <= 1023, i32 n <= 65537, i64 n <= 65537,
 *            i128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static seq_t A318317_mul2(seq_t x, int s)
{
    while (s-- > 0) x = x * 2;
    return x;
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    if (m <= 1) return (seq_t)1;

    seq_t total_num = 1;
    int total_e = 0;

    uint64_t p = 2;
    while (m > 1) {
        if (p > m / p) p = m;               /* remaining m is prime */
        if (m % p == 0) {
            int k = 0;
            do { m /= p; ++k; } while (m % p == 0);

            seq_t N[70];
            int E[70];
            N[0] = 1; E[0] = 0;
            for (int t = 1; t <= k; ++t) {
                int M = 0;
                for (int i = 1; i < t; ++i) {
                    int ee = E[i] + E[t - i];
                    if (ee > M) M = ee;
                }
                seq_t S = 0;
                for (int i = 1; i < t; ++i) {
                    int ee = E[i] + E[t - i];
                    S += A318317_mul2(N[i] * N[t - i], M - ee);
                }
                seq_t num = A318317_mul2((seq_t)(p - 1), M) - S;
                int e = M + 1;
                if (num == 0) { e = 0; }
                else {
                    while (e > 0 && num % 2 == 0) { num /= 2; --e; }
                }
                N[t] = num; E[t] = e;
            }
            total_num *= N[k];
            total_e += E[k];
        }
        ++p;
    }
    while (total_e > 0 && total_num % 2 == 0) { total_num /= 2; --total_e; }
    return total_num;
}
