/*
 * A026253  a(n) = (1/2)*s(n), where s(n) is the n-th even number in A026250.
 *          Also a(n) = position of n in A026253.
 * https://oeis.org/A026253
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = s(n)/2, where s(n) is the n-th even term of A026250
 *            (A026250 swaps floor(k*sqrt(2)) and floor(k*(2+sqrt(2))));
 *            computed by scanning m = 1, 2, ... and evaluating A026250(m)
 *            with a Beatty binary search
 * Range:     u8 n <= 60, u16 n <= 60, u32 n <= 60, u64 n <= 60, u128 n <= 60,
 *            big any n
 * Validated: partial, pass, 60 terms through n = 60 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A026253_isqrt(unsigned __int128 x)
{
    uint64_t low = 0, high = (uint64_t)1 << 63, ans = 0;
    while (low <= high) {
        uint64_t mid = low + ((high - low) >> 1);
        unsigned __int128 msq = (unsigned __int128)mid * mid;
        if (msq <= x) {
            ans = mid;
            low = mid + 1;
        } else {
            if (mid == 0) break;
            high = mid - 1;
        }
    }
    return ans;
}

/* floor(k*sqrt(2)) */
static uint64_t A026253_beatty(uint64_t k)
{
    unsigned __int128 v = (unsigned __int128)k * k;
    v <<= 1;
    return A026253_isqrt(v);
}

static uint64_t A026253_find_s(uint64_t n)
{
    uint64_t low = 1, high = n;
    while (low <= high) {
        uint64_t mid = low + ((high - low) >> 1);
        uint64_t s = A026253_beatty(mid);
        if (s == n) return mid;
        if (s < n) low = mid + 1;
        else high = mid - 1;
    }
    return 0;
}

static uint64_t A026253_find_t(uint64_t n)
{
    uint64_t low = 1, high = n;
    while (low <= high) {
        uint64_t mid = low + ((high - low) >> 1);
        uint64_t t = 2 * mid + A026253_beatty(mid);
        if (t == n) return mid;
        if (t < n) low = mid + 1;
        else high = mid - 1;
    }
    return 0;
}

/* A026250(m) */
static uint64_t A026253_a250(uint64_t m)
{
    uint64_t k = A026253_find_s(m);
    if (k != 0) return 2 * k + m;
    k = A026253_find_t(m);
    return A026253_beatty(k);
}

seq_t a(idx_t n)
{
    uint64_t count = 0;
    uint64_t m = 0;
    for (;;) {
        m++;
        uint64_t v = A026253_a250(m);
        if ((v & 1) == 0) {
            count++;
            if (count == (uint64_t)n) return (seq_t)(v / 2);
        }
    }
}
