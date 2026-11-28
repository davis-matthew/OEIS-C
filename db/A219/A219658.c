/*
 * A219658  Complement of A219650. Natural numbers that do not occur in
 *          A219651.
 * https://oeis.org/A219658
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th positive integer not of the form m - s(m), where
 *            s(m) is the digit sum of m in factorial base (A219651(m) = m -
 *            s(m)); found by a scan of m = 0, 1, 2, ..., recording the gaps
 *            in the nondecreasing sequence A219651
 * Range:     u8 n <= 124, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A219651_f(uint64_t m)
{
    uint64_t sum = 0, t = m, base = 2;
    while (t > 0) {
        sum += t % base;
        t /= base;
        base++;
    }
    return m - sum;
}

seq_t a(idx_t n)
{
    uint64_t prev = 0;
    uint64_t count = 0;
    uint64_t target = (uint64_t)n;
    for (uint64_t m = 1;; m++) {
        uint64_t cur = A219651_f(m);
        if (cur > prev + 1) {
            uint64_t gaps = cur - prev - 1;
            if (count + gaps >= target)
                return (seq_t)(prev + (target - count));
            count += gaps;
        }
        prev = cur;
    }
}
