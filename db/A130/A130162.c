/*
 * A130162  Triangle read by rows: A051731 * A000837 as a diagonalized matrix.
 * https://oeis.org/A130162
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = A051731(n,k) * A000837(k) = [k divides n] * A000837(k),
 *            1<=k<=n, read by rows; A000837(k) = Sum_{d|k}
 *            mu(d)*A000041(k/d), A000041 by Euler's pentagonal recurrence
 * Range:     u8 n <= 78, u16 n <= 78, u32 n <= 78, u64 n <= 78, u128 n <= 78,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 78 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

static int T130162_mu(uint64_t m) {
    int r = 1;
    uint64_t q;
    for (q = 2; q * q <= m; q++) {
        if (m % q == 0) {
            m /= q;
            if (m % q == 0) return 0;
            r = -r;
        }
    }
    if (m > 1) r = -r;
    return r;
}

static seq_t A000837_val(uint64_t n) {
    seq_t *p;
    seq_t pos, neg, result;
    uint64_t m, k, d;

    if (n == 0) return 1;
    p = mem_new(seq_t, (size_t)(n + 1));
    p[0] = 1;
    for (m = 1; m <= n; m++) {
        pos = 0;
        neg = 0;
        for (k = 1;; k++) {
            uint64_t g1 = k * (3 * k - 1) / 2;
            uint64_t g2 = k * (3 * k + 1) / 2;
            if (g1 > m) break;
            if (k & 1) {
                pos += p[m - g1];
                if (g2 <= m) pos += p[m - g2];
            } else {
                neg += p[m - g1];
                if (g2 <= m) neg += p[m - g2];
            }
        }
        p[m] = pos - neg;
    }
    pos = 0;
    neg = 0;
    for (d = 1; d <= n; d++) {
        if (n % d == 0) {
            int mu = T130162_mu(d);
            if (mu == 1) pos += p[n / d];
            else if (mu == -1) neg += p[n / d];
        }
    }
    result = pos - neg;
    mem_free(p);
    return result;
}

seq_t a(idx_t n)
{
    uint64_t lo = 1, hi = (uint64_t)n;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        unsigned __int128 cum = (unsigned __int128)mid * (mid + 1) / 2;
        if (cum >= (unsigned __int128)n) hi = mid;
        else lo = mid + 1;
    }
    uint64_t r = lo;
    uint64_t k = (uint64_t)n - r * (r - 1) / 2;
    if (r % k != 0) return 0;
    return A000837_val(k);
}
