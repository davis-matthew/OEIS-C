/*
 * A359581  a(n) = (-1)^A329697(n).
 * https://oeis.org/A359581
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, mult, easy
 * Formula:   a(n) = (-1)^A329697(n), where A329697(n) = 0 if n is a power of
 *            2, else 1 + A329697(n - n/LPF(n)), LPF = largest prime factor
 * Range:     i8 n <= 16384, i16 n <= 16384, i32 n <= 16384, i64 n <= 16384,
 *            i128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static uint64_t A359581_lpf(uint64_t m)
{
    uint64_t largest = 1;
    while ((m & 1ULL) == 0) {
        largest = 2;
        m >>= 1;
    }
    for (uint64_t f = 3; f <= m / f; f += 2) {
        if (m % f == 0) {
            largest = f;
            while (m % f == 0)
                m /= f;
        }
    }
    if (m > 1)
        largest = m;
    return largest;
}

seq_t a(idx_t n)
{
    uint64_t k = (uint64_t)n;
    unsigned cnt = 0;
    while (k > 1) {
        while ((k & 1ULL) == 0)
            k >>= 1;
        if (k == 1)
            break;
        uint64_t p = A359581_lpf(k);
        k -= k / p;
        cnt++;
    }
    return (cnt & 1u) ? (seq_t)-1 : (seq_t)1;
}
