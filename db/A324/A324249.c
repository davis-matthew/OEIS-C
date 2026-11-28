/*
 * A324249  Dropping times (A122458) exceeding 5 for odd numbers under reduced
 *          Collatz iteration corresponding to A324248.
 * https://oeis.org/A324249
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A122458((A324248(n)-1)/2), where A324248 lists odd m>1
 *            whose reduced Collatz dropping time is >= 6; computed by search
 *            over odd m
 * Range:     u8 none, u16 n <= 50, u32 n <= 59, u64 n <= 59, u128 n <= 59,
 *            big any n
 * Validated: partial, pass, 59 terms through n = 59 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>

static seq_t A324249_drop(seq_t start)
{
    seq_t x = start;
    seq_t count = 0;
    do {
        seq_t t = 3 * x + 1;
        while ((t & 1) == 0) t >>= 1;
        x = t;
        count++;
    } while (x >= start);
    return count;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    idx_t found = 0;
    seq_t m = 3;
    for (;; m += 2) {
        seq_t d = A324249_drop(m);
        if (d >= 6) {
            found++;
            if (found == n) return d;
        }
    }
}
