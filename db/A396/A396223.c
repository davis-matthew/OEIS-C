/*
 * A396223  a(n) is the largest integer area attainable by a polygon with side
 *          lengths divisors(A005101(n)).
 * https://oeis.org/A396223
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, nice
 * Formula:   m = A005101(n) (n-th abundant number); with sides d | m and
 *            longest side m: if sum_{d|m,d<m} arcsin(d/m) < Pi/2 (semicyclic
 *            case) a(n) = floor(Sum_{d|m} (d/2)*sqrt(m^2/4 - d^2/4)),
 *            otherwise a(n) = floor(Sum_{d|m} (d/2)*sqrt(R^2 - d^2/4)) where
 *            R solves Sum_{d|m} arcsin(d/(2R)) = Pi (found by bis...
 * Range:     u8 n <= 4, u16 n <= 45, u32 n <= 45, u64 n <= 45, u128 n <= 45,
 *            big any n
 * Validated: partial, pass, 45 terms through n = 45 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include <math.h>

static long long A005101_sum_of_divisors(long long m) {
    long long sum = 1 + m;
    for (long long i = 2; i * i <= m; i++) {
        if (m % i == 0) {
            sum += i;
            if (i != m / i) sum += m / i;
        }
    }
    return sum;
}

static long long A005101_a(idx_t n) {
    idx_t count = 0;
    long long m = 11;
    while (count < n) {
        m++;
        if (A005101_sum_of_divisors(m) > 2 * m) count++;
    }
    return m;
}

static long double A396223_fsum(const long long *d, int k, long double R) {
    long double s = 0;
    for (int i = 0; i < k; i++) {
        long double x = (long double)d[i] / (2.0L * R);
        if (x > 1.0L) x = 1.0L;
        s += asinl(x);
    }
    return s;
}

static long double A396223_tri(const long long *d, int k, long double R) {
    long double s = 0;
    for (int i = 0; i < k; i++) {
        long double v = R * R - (long double)d[i] * (long double)d[i] / 4.0L;
        if (v < 0) v = 0;
        s += ((long double)d[i] / 2.0L) * sqrtl(v);
    }
    return s;
}

seq_t a(idx_t n) {
    long long m = A005101_a(n);
    static long long d[8192];
    int k = 0;
    long long sigma = 0;
    for (long long i = 1; i * i <= m; i++) {
        if (m % i == 0) {
            d[k++] = i;
            sigma += i;
            if (i != m / i) { d[k++] = m / i; sigma += m / i; }
        }
    }
    const long double PI = 3.14159265358979323846264338327950288L;
    long double half = (long double)m / 2.0L;
    long double area;
    long double f0 = A396223_fsum(d, k, half);
    if (f0 < PI) {
        /* semicyclic limit: longest side becomes a diameter */
        area = A396223_tri(d, k, half);
    } else {
        long double lo = half, hi = (long double)sigma;
        for (int it = 0; it < 300; it++) {
            long double mid = (lo + hi) / 2.0L;
            if (A396223_fsum(d, k, mid) > PI) lo = mid; else hi = mid;
        }
        area = A396223_tri(d, k, (lo + hi) / 2.0L);
    }
    long long r = (long long)floorl(area + 1e-7L);
    seq_t res = 0;
    seq_t p = 1;
    while (r > 0) {
        if (r & 1) res += p;
        p += p;
        r >>= 1;
    }
    return res;
}
