/*
 * A276581  After a(0)=0, each n occurs A261224(n) times.
 * https://oeis.org/A276581
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0)=0; for n>=1, value n occurs A261224(n) times, in increasing
 *            order (computed by cumulative search over A261224)
 * Range:     u8 n <= 9996, u16 n <= 9996, u32 n <= 9996, u64 n <= 9996,
 *            u128 n <= 9996, big any n
 * Validated: full, pass, 9997 terms through n = 9996 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static uint64_t A276581_isqrt64(uint64_t x)
{
    uint64_t lo = 0, hi = x;
    while (lo <= hi) {
        uint64_t mid = lo + ((hi - lo) >> 1);
        __uint128_t sq = (__uint128_t)mid * mid;
        if (sq == x)
            return mid;
        if (sq < x)
            lo = mid + 1;
        else
            hi = mid - 1;
    }
    return hi;
}

static uint64_t A276581_greedy_count(uint64_t k)
{
    uint64_t cnt = 0;
    uint64_t rem = k;
    while (rem > 0) {
        uint64_t s = A276581_isqrt64(rem);
        rem -= s * s;
        cnt++;
    }
    return cnt;
}

static uint64_t A276581_A261224(uint64_t n)
{
    uint64_t target = n * n - 1;
    uint64_t k = (n + 1) * (n + 1) - 1;
    uint64_t steps = 0;
    while (k > target) {
        k -= A276581_greedy_count(k);
        steps++;
    }
    return steps;
}

seq_t a(idx_t m)
{
    if (m == 0)
        return (seq_t)0;
    uint64_t pos = 1;
    uint64_t n = 1;
    for (;;) {
        uint64_t c = A276581_A261224(n);
        if ((uint64_t)m < pos + c)
            return (seq_t)n;
        pos += c;
        n++;
    }
}
