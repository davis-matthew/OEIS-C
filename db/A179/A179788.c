/*
 * A179788  2*r(n)-1 where r(n) is the sequence of records positions of
 *          A179787.
 * https://oeis.org/A179788
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 2*r(n)-1, where r(n) is the n-th (strict) record position
 *            of A179787; found by search over A179787
 * Range:     u8 n <= 20, u16 n <= 36, u32 n <= 36, u64 n <= 36, u128 n <= 36,
 *            big any n
 * Validated: partial, pass, 36 terms through n = 36 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A179787_period(uint64_t m)
{
    uint64_t k = m - 1;
    uint64_t x = 3 * (k >> 1) + (k & 1) + 1;
    uint64_t cur = 1, step = 0;
    do {
        uint64_t sum = x + cur;
        while (sum % 3 == 0) sum /= 3;
        cur = sum;
        ++step;
    } while (cur != 1);
    return step;
}

seq_t a(idx_t n)
{
    uint64_t best = 0, count = 0, m;
    for (m = 1;; ++m) {
        uint64_t p = A179787_period(m);
        if (p > best) {
            best = p;
            ++count;
            if (count == (uint64_t)n) return (seq_t)(2 * m - 1);
        }
    }
}
