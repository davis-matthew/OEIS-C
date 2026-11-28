/*
 * A058633  Partial sums of A006577.
 * https://oeis.org/A058633
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..n} A006577(i), where A006577(i) is the number
 *            of halving and tripling steps for i to reach 1 in the 3x+1
 *            problem
 * Range:     u8 n <= 24, u16 n <= 702, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big n <= 5983
 * Validated: full, timeout, 5983 terms through n = 5983 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A006577_a(idx_t n)
{
    seq_t x = (seq_t)n;
    seq_t steps = 0;
    while (x != 1) {
        if (x % 2 == 0) {
            x = x / 2;
        } else {
            x = 3 * x + 1;
        }
        steps++;
    }
    return steps;
}

seq_t a(idx_t n)
{
    seq_t total = 0;
    idx_t i;
    for (i = 1; i <= n; i++) {
        total += A006577_a(i);
    }
    return total;
}
