/*
 * A334861  a(n) = A329697(n) + A331410(n).
 * https://oeis.org/A334861
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A329697(n) + A331410(n), where A329697 counts iterations
 *            of k -> k - k/p and A331410 counts iterations of k -> k + k/p (p
 *            = largest prime factor of k) until a power of 2 is reached
 * Range:     u8 n <= 65537, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>

static uint64_t A334861_lpf(uint64_t m)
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

static uint64_t A334861_count(uint64_t k, bool up)
{
    uint64_t cnt = 0;
    while (k > 1 && (k & (k - 1)) != 0) {
        uint64_t p = A334861_lpf(k);
        if (up)
            k += k / p;
        else
            k -= k / p;
        ++cnt;
    }
    return cnt;
}

seq_t a(idx_t n)
{
    if (n <= 1)
        return 0;
    uint64_t c = A334861_count((uint64_t)n, false) + A334861_count((uint64_t)n, true);
    return (seq_t)c;
}
