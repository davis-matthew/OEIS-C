/*
 * A392646  a(n) is the number of solutions of the equation (x^2 + y^2 +
 *          z^2)/(x*y-x*z+y*z) = A392201(n) such that x, y, z are in {1,...,
 *          A392201(n)}.
 * https://oeis.org/A392646
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of (x,y,z) in {1..k}^3 with x^2+y^2+z^2 =
 *            k*(x*y-x*z+y*z), k = A392201(n); computed by search (solve the
 *            quadratic in z for each x,y)
 * Range:     u8 n <= 70, u16 n <= 70, u32 n <= 70, u64 n <= 70, u128 n <= 70,
 *            big any n
 * Validated: partial, pass, 70 terms through n = 70 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <math.h>

/* k good iff (k-2)(k+1) has no prime p = 2 mod 3 with odd exponent (k=2 included) */
static bool a392646_good_k(uint64_t k)
{
    if (k < 2) return false;
    if (k == 2) return true;
    uint64_t m = (k - 2) * (k + 1);
    for (uint64_t p = 2; p * p <= m; ++p) {
        if (m % p == 0) {
            int e = 0;
            while (m % p == 0) { m /= p; ++e; }
            if ((e & 1) && p % 3 == 2) return false;
        }
    }
    if (m > 1 && m % 3 == 2) return false;
    return true;
}

static long long a392646_isqrt(long long D)
{
    long long s = (long long)sqrtl((long double)D);
    while (s * s > D) --s;
    while ((s + 1) * (s + 1) <= D) ++s;
    return s;
}

static uint64_t a392646_kth(uint64_t n)
{
    static uint64_t ks[4096];
    static uint64_t cnt = 0;
    static uint64_t last = 1;
    while (cnt < n && cnt < 4096) {
        ++last;
        if (a392646_good_k(last)) ks[cnt++] = last;
    }
    return ks[n - 1];
}

extern seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    long long k = (long long)a392646_kth((uint64_t)n);
    unsigned long long count = 0;
    for (long long x = 1; x <= k; ++x) {
        for (long long y = 1; y <= k; ++y) {
            long long d = x - y;
            long long D = k * k * d * d - 4 * (x * x + y * y - k * x * y);
            if (D < 0) continue;
            long long s = a392646_isqrt(D);
            if (s * s != D) continue;
            long long base = -k * d;
            long long num = base + s;
            if (num > 0 && (num % 2) == 0 && num / 2 <= k) ++count;
            if (s != 0) {
                num = base - s;
                if (num > 0 && (num % 2) == 0 && num / 2 <= k) ++count;
            }
        }
    }
    return (seq_t)count;
}
