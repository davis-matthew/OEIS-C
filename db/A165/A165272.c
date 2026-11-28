/*
 * A165272  First differences of A165271.
 * https://oeis.org/A165272
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A165271(n+1) - A165271(n), where A165271(n) = number of
 *            subsets of the 14 areas {3,3,6,6,6,6,9,12,12,12,12,12,21,24}
 *            with sum 3n (subset enumeration)
 * Range:     i8 n <= 71, i16 n <= 71, i32 n <= 71, i64 n <= 71, i128 n <= 71,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 71 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>

static seq_t A165271_a(idx_t n)
{
    static const int areas[14] = {
        3, 3, 6, 6, 6, 6, 9,
        12, 12, 12, 12, 12,
        21, 24
    };
    static seq_t sumCnt[150];
    static bool initialized = false;

    if (!initialized) {
        for (int i = 0; i < 150; ++i) sumCnt[i] = 0;
        const size_t totalMasks = (size_t)1 << 14;
        for (size_t mask = 0; mask < totalMasks; ++mask) {
            int sum = 0;
            for (int i = 0; i < 14; ++i) {
                if (mask & ((size_t)1 << i))
                    sum += areas[i];
            }
            ++sumCnt[sum];
        }
        initialized = true;
    }

    if (n > (idx_t)48)
        return (seq_t)0;

    return sumCnt[(size_t)(n * (idx_t)3)];
}

seq_t a(idx_t n)
{
    if (n > (idx_t)48)
        return (seq_t)0;
    return A165271_a(n + 1) - A165271_a(n);
}
