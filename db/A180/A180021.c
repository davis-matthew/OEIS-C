/*
 * A180021  Second differences of sequence A180005.
 * https://oeis.org/A180021
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A180005(n) - 2*A180005(n-1) + A180005(n-2), where
 *            A180005(i) is found by binary search: (first integer d >=
 *            max(i,3) with d!/((d-i)!*d^i) >= 1/2) - i
 * Range:     u8 n <= 107, u16 n <= 107, u32 n <= 107, u64 n <= 107,
 *            u128 n <= 107, big any n
 * Validated: partial, pass, 105 terms through n = 107 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <math.h>
#include <stdint.h>
#include <stdbool.h>

/* A180005(i): d ranges over integers d > 2 (d >= max(i,3)); count of d for which
   1 - prod_{k=1}^{i-1} (1 - k/d) > 1/2 holds before the first failure. */
static long long A180005_a(idx_t i) {
    long double ln2 = logl(2.0L);
    long double il = (long double)i;
    long double m = il - 1.0L;
    long double S1 = 0, S2 = 0, S3 = 0, S4 = 0, S5 = 0;
    bool direct = (i <= 5000);
    if (!direct) {
        S1 = m * (m + 1) / 2;
        S2 = m * (m + 1) * (2 * m + 1) / 6;
        S3 = S1 * S1;
        S4 = m * (m + 1) * (2 * m + 1) * (3 * m * m + 3 * m - 1) / 30;
        S5 = m * m * (m + 1) * (m + 1) * (2 * m * m + 2 * m - 1) / 12;
    }
    idx_t lo = (i < 3) ? 3 : i;
    idx_t hi = i * i * 2 + 10;
    if (hi < lo) hi = lo;
    while (lo < hi) {
        idx_t mid = lo + (hi - lo) / 2;
        long double d = (long double)mid;
        long double lnP;
        if (direct) {
            lnP = 0;
            for (idx_t k = 1; k < i; k++)
                lnP += log1pl(-(long double)k / d);
        } else {
            long double x = 1.0L / d;
            lnP = -(S1 * x + S2 * x * x / 2 + S3 * x * x * x / 3
                    + S4 * x * x * x * x / 4 + S5 * x * x * x * x * x / 5);
        }
        if (lnP + ln2 >= 0) hi = mid;
        else lo = mid + 1;
    }
    return (long long)lo - (long long)i;
}

seq_t a(idx_t n) {
    long long v = A180005_a(n) - 2 * A180005_a(n - 1) + A180005_a(n - 2);
    return (seq_t)v;
}
