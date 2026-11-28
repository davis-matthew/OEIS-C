/*
 * A068906  Square array read by ascending antidiagonals of partitions of k
 *          modulo n.
 * https://oeis.org/A068906
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = A051127(n, A000041(k)) = p(k) mod n, read by ascending
 *            antidiagonals; p(k) is computed mod n with Euler's pentagonal
 *            recurrence, p(0) = 1
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    /* smallest d with d(d+1)/2 >= n */
    uint64_t lo = 1, hi = (uint64_t)1 << 33;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        unsigned __int128 t = (unsigned __int128)mid * (mid + 1) / 2;
        if (t >= n) hi = mid; else lo = mid + 1;
    }
    uint64_t d = lo;
    unsigned __int128 prev = (unsigned __int128)(d - 1) * d / 2;
    uint64_t offset = (uint64_t)(n - prev - 1);
    uint64_t r = offset + 1;   /* modulus (row) */
    uint64_t k = d - offset;   /* column */

    uint64_t *p = (uint64_t *)malloc((size_t)(k + 1) * sizeof(uint64_t));
    uint64_t m, j;
    p[0] = 1 % r;
    for (m = 1; m <= k; m++) {
        uint64_t pos = 0, neg = 0;
        for (j = 1;; j++) {
            uint64_t g1 = j * (3 * j - 1) / 2;
            uint64_t g2 = j * (3 * j + 1) / 2;
            if (g1 > m) break;
            uint64_t s = p[m - g1];
            if (g2 <= m) s = (s + p[m - g2]) % r;
            if (j & 1) pos = (pos + s) % r;
            else neg = (neg + s) % r;
        }
        p[m] = (pos + r - neg) % r;
    }
    uint64_t res = p[k];
    free(p);
    return (seq_t)res;
}
