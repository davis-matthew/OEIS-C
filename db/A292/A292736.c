/*
 * A292736  Numbers in which 6 outnumbers all other digits together.
 * https://oeis.org/A292736
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, look, easy
 * Formula:   not stated
 * Range:     u8 n <= 3, u16 n <= 395, u32 n <= 7546, u64 n <= 7406,
 *            u128 n <= 7487, big n <= 8235
 * Validated: full, timeout, 8235 terms through n = 8235 (2026-11-20)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

/* Computes a(n) for OEIS A292736: Numbers in which the digit 6 outnumbers
 * all other digits together.  The value is found by brute‑force scanning of
 * integers, checking for the digit–count condition.  The function works
 * for any build where `idx_t` is an unsigned integer type (uint64_t).
 * It returns the result as a `seq_t`. */
#include <stdbool.h>

static bool has_majority_six(idx_t x)
{
    unsigned cnt6 = 0, cnt_other = 0;
    do {
        uint8_t d = x % 10;
        if (d == 6)
            ++cnt6;
        else
            ++cnt_other;
        x /= 10;
    } while (x);
    return cnt6 > cnt_other;
}

seq_t a(idx_t n)
{
    if (n == 0)   /* offset starts at 1; 0 is undefined, return 0 */
        return (seq_t)0;

    idx_t found = 0;
    for (idx_t x = 6; ; ++x) {
        if (has_majority_six(x)) {
            ++found;
            if (found == n)
                return (seq_t)x;
        }
    }
}
