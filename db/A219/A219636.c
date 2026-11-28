/*
 * A219636  Complement of A035336.
 * https://oeis.org/A219636
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th nonnegative integer not of the form
 *            2*floor(k*phi)+k-1 (A035336), phi=(1+sqrt(5))/2; computed by
 *            linear scan
 * Range:     u8 n <= 196, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A219636_t(uint64_t k)
{
    /* A035336(k) = 2*floor(k*phi) + k - 1, floor(k*phi) = (k + floor(k*sqrt5))/2 */
    unsigned __int128 lo = (unsigned __int128)2 * k;
    unsigned __int128 hi = (unsigned __int128)3 * k;
    unsigned __int128 target = (unsigned __int128)5 * k * k;
    while (lo < hi) {
        unsigned __int128 mid = (lo + hi + 1) >> 1;
        if (mid * mid <= target) lo = mid;
        else hi = mid - 1;
    }
    uint64_t fl = (uint64_t)((k + lo) / 2);
    return 2 * fl + k - 1;
}

seq_t a(idx_t n)
{
    uint64_t j = 1;
    uint64_t nxt = A219636_t(1);
    uint64_t cnt = 0;
    uint64_t v;
    for (v = 0;; v++) {
        while (nxt < v) {
            j++;
            nxt = A219636_t(j);
        }
        if (nxt != v) {
            cnt++;
            if (cnt == (uint64_t)n) return (seq_t)v;
        }
    }
}
