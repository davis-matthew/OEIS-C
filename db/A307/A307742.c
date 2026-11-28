/*
 * A307742  Quasi-logarithm A064097(n) of von Mangoldt's exponential function
 *          A014963(n).
 * https://oeis.org/A307742
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A064097(p) if n = p^k (k >= 1), else 0; A064097(1) = 0,
 *            A064097(p) = 1 + A064097(p-1), A064097(u*v) = A064097(u) +
 *            A064097(v)
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A064097_f(idx_t m)
{
    if (m <= 1) return (seq_t)0;
    seq_t sum = 0;
    idx_t t = m;
    for (idx_t p = 2; p <= t / p; ++p) {
        if (t % p == 0) {
            int e = 0;
            while (t % p == 0) { t /= p; ++e; }
            sum += (seq_t)e * A064097_f(p);
        }
    }
    if (t > 1) {
        if (t == m) return (seq_t)1 + A064097_f(m - 1);   /* m is prime */
        sum += A064097_f(t);
    }
    return sum;
}

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)0;
    idx_t p = 0;
    for (idx_t i = 2; i <= n / i; ++i) {
        if (n % i == 0) { p = i; break; }
    }
    if (p == 0) p = n;   /* n is prime */
    idx_t t = n;
    while (t % p == 0) t /= p;
    if (t != 1) return (seq_t)0;
    return A064097_f(p);
}
