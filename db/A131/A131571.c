/*
 * A131571  Fixed points of the map m -> powerback(m) (see A133048 for
 *          definition).
 * https://oeis.org/A131571
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th fixed point of powerback (A133048); computed by
 *            search over m up to 2*10^8, with a(1)=0
 * Range:     u8 n <= 11, u16 n <= 11, u32 n <= 12, u64 n <= 12, u128 n <= 12,
 *            big any n
 * Validated: partial, pass, 12 terms through n = 12 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A131571_fixed(uint64_t m)
{
    if (m < 10) return true;
    uint64_t t = m;
    while (t % 10 == 0) t /= 10;
    uint64_t prod = 1;
    while (t > 0) {
        uint64_t base = t % 10;
        t /= 10;
        uint64_t e = 1;
        if (t > 0) {
            e = t % 10;
            t /= 10;
        }
        if (base == 0 && e > 0) return false;
        for (uint64_t i = 0; i < e; i++) prod *= base;
        if (prod > m) return false;
    }
    return prod == m;
}

seq_t a(idx_t n)
{
    static uint64_t found[64];
    static int cnt = 0;
    static uint64_t next = 0;
    static bool init = false;
    const uint64_t LIMIT = 200000000ULL;

    if (!init) {
        init = true;
        for (int d = 0; d < 10; d++) found[cnt++] = (uint64_t)d;
        next = 10;
    }
    if (n < 1) return (seq_t)0;
    while ((idx_t)cnt < n && next <= LIMIT && cnt < 64) {
        if (A131571_fixed(next)) found[cnt++] = next;
        next++;
    }
    if ((idx_t)cnt >= n) return (seq_t)found[n - 1];
    return (seq_t)0;
}
