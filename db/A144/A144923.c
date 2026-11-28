/*
 * A144923  Triangle read by rows: |A144912(b, b^2 + k)| if it is prime and 0
 *          otherwise, with rows b in {2, 4, 6, ...} and columns k in {0, 1,
 *          3, 4, 6, 7, ..., b}.
 * https://oeis.org/A144923
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn, base, easy, tabf
 * Formula:   a(n) = |A144912(b, b^2+k)| if prime, else 0, where A144912(b,m)
 *            = 2*(sum of base-b digits of m) - (number of base-b
 *            digits)*(b-1); the flat index n runs over rows b=2,4,6,... with
 *            columns k in {0,1,3,4,6,7,...,b} (k mod 3 != 2, k<=b)
 * Range:     u8 n <= 70, u16 n <= 70, u32 n <= 70, u64 n <= 70, u128 n <= 70,
 *            big any n
 * Validated: partial, pass, 69 terms through n = 70 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A144923_isprime(unsigned long long v)
{
    if (v < 2) return false;
    for (unsigned long long d = 2; d * d <= v; d++)
        if (v % d == 0) return false;
    return true;
}

seq_t a(idx_t n)
{
    if (n < 2) return (seq_t)0;
    unsigned long long idx = (unsigned long long)(n - 2);
    unsigned long long b = 2;
    for (;;) {
        unsigned long long cnt = (b + 1) - (b + 1) / 3;
        if (idx < cnt) break;
        idx -= cnt;
        b += 2;
    }
    unsigned long long k = idx + idx / 2;
    unsigned long long N = b * b + k;
    long long s = 0, digits = 0;
    unsigned long long t = N;
    while (t > 0) {
        s += (long long)(t % b);
        t /= b;
        digits++;
    }
    long long v = 2 * s - digits * (long long)(b - 1);
    if (v < 0) v = -v;
    if (A144923_isprime((unsigned long long)v)) return (seq_t)v;
    return (seq_t)0;
}
