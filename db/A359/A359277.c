/*
 * A359277  Intersection of A026430 and (1 + A285953).
 * https://oeis.org/A359277
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = n-th positive term of A026430 (partial sums of
 *            1+Thue-Morse) that is not in {1} U A285953, where A285953(m) =
 *            3m-1+parity(popcount(2m-1)); found by a linear scan
 * Range:     u8 n <= 58, u16 n <= 58, u32 n <= 58, u64 n <= 58, u128 n <= 58,
 *            big any n
 * Validated: partial, pass, 58 terms through n = 58 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A359277_in_v(uint64_t s)
{
    if (s == 1) return true;
    uint64_t r = s % 3;
    if (r == 1) return false;
    if (r == 2) {
        uint64_t m = (s + 1) / 3;
        return __builtin_parityll(2 * m - 1) == 0;
    }
    uint64_t m = s / 3;
    if (m == 0) return false;
    return __builtin_parityll(2 * m - 1) == 1;
}

seq_t a(idx_t n)
{
    uint64_t s = 0;
    uint64_t count = 0;
    for (uint64_t i = 0;; ++i) {
        s += 1 + (uint64_t)__builtin_parityll(i);
        if (!A359277_in_v(s)) {
            if (++count == (uint64_t)n) return (seq_t)s;
        }
    }
}
