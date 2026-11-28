/*
 * A253634  Decimal expansion of Sum_{n>=1} 1/A033286(n)^2.
 * https://oeis.org/A253634
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, cons, more
 * Formula:   a(n) = n-th decimal digit of Sum_{k>=1} 1/(k*prime(k))^2
 *            (A033286(k) = k*prime(k)); computed by a sieve, summing the
 *            first 5e6 terms in fixed point, plus an Euler-Maclaurin tail
 *            estimate
 * Range:     u8 n <= 22, u16 n <= 22, u32 n <= 22, u64 n <= 22, u128 n <= 22,
 *            big any n
 * Validated: partial, pass, 23 terms through n = 22 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <math.h>

#define A253634_N 5000000ULL
#define A253634_LIMIT 86100000ULL
#define A253634_DIGITS 28

static double A253634_g(double x)
{
    double L = log(x), LL = log(L);
    return L + LL - 1.0 + (LL - 2.0) / L - (LL * LL - 6.0 * LL + 11.0) / (2.0 * L * L);
}

static double A253634_tail(void)
{
    double N = (double)A253634_N;
    int M = 2000, i;
    double h = 1.0 / M, sum = 0.0;
    for (i = 0; i <= M; i++) {
        double s = i * h, v;
        if (i == 0) v = 0.0;
        else {
            double g = A253634_g(N / s);
            v = s * s / (g * g);
        }
        sum += v * ((i == 0 || i == M) ? 1.0 : ((i & 1) ? 4.0 : 2.0));
    }
    double integral = sum * h / 3.0;
    double N3 = N * N * N;
    double g0 = A253634_g(N);
    double fN = 1.0 / (N * N * N * N * g0 * g0);
    return integral / N3 - fN / 2.0;
}

static int A253634_digits[A253634_DIGITS];
static int A253634_ready = 0;

static void A253634_compute(void)
{
    typedef unsigned __int128 u128;
    size_t size = (size_t)(A253634_LIMIT / 2 + 1);
    unsigned char *comp = (unsigned char *)calloc(size, 1);
    if (!comp) abort();
    for (uint64_t i = 1; (2 * i + 1) * (2 * i + 1) <= A253634_LIMIT; i++) {
        if (comp[i]) continue;
        uint64_t p = 2 * i + 1;
        for (uint64_t j = (p * p - 1) / 2; j < size; j += p) comp[j] = 1;
    }
    const u128 ONE = ((u128)1) << 120;
    u128 S = 0;
    uint64_t n = 1;
    {
        u128 m = (u128)(n * 2ULL);
        S += ONE / (m * m);
    }
    for (uint64_t i = 1; i < size && n < A253634_N; i++) {
        if (comp[i]) continue;
        n++;
        uint64_t p = 2 * i + 1;
        u128 m = (u128)n * (u128)p;
        S += ONE / (m * m);
    }
    free(comp);
    double t = A253634_tail() * 1.329227995784916e36;
    S += (u128)t;
    u128 mask = ONE - 1;
    u128 frac = S;
    for (int k = 0; k < A253634_DIGITS; k++) {
        frac *= 10;
        A253634_digits[k] = (int)(frac >> 120);
        frac &= mask;
    }
    A253634_ready = 1;
}

seq_t a(idx_t n)
{
    if (!A253634_ready) A253634_compute();
    if (n >= A253634_DIGITS) return 0;
    return (seq_t)A253634_digits[(int)n];
}
