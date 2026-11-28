/*
 * A349139  a(n) = Sum_{d|n} A322582(d) * A348507(n/d), where A322582(n) = n -
 *          A003958(n) and A348507(n) = A003959(n) - n.
 * https://oeis.org/A349139
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{d|n} A322582(d)*A348507(n/d), A322582(n) = n -
 *            A003958(n), A348507(n) = A003959(n) - n
 * Range:     u8 n <= 47, u16 n <= 959, u32 n <= 16384, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* A003958 (mode 0) or A003959 (mode 1): multiplicative, a(p^e) = (p-1)^e or (p+1)^e */
static seq_t A349139_mult(uint64_t m, int plus)
{
    seq_t prod = 1;
    for (uint64_t p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            seq_t base = plus ? (seq_t)(p + 1) : (seq_t)(p - 1);
            while (m % p == 0) {
                m /= p;
                prod *= base;
            }
        }
    }
    if (m > 1) {
        prod *= plus ? (seq_t)(m + 1) : (seq_t)(m - 1);
    }
    return prod;
}

static seq_t A349139_f(uint64_t d)
{
    return (seq_t)d - A349139_mult(d, 0);
}

static seq_t A349139_g(uint64_t m)
{
    return A349139_mult(m, 1) - (seq_t)m;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    seq_t sum = 0;
    for (uint64_t d = 1; d * d <= N; d++) {
        if (N % d == 0) {
            uint64_t e = N / d;
            sum += A349139_f(d) * A349139_g(e);
            if (e != d) {
                sum += A349139_f(e) * A349139_g(d);
            }
        }
    }
    return sum;
}
