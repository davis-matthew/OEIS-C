/*
 * A100801  a(n) = A100800(n)/n.
 * https://oeis.org/A100801
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, easy, nonn
 * Formula:   a(n) = A100800(n)/n, where A100800(n) is the first iterate of
 *            f(m) = m + digitsum(m), starting at f(n), that is divisible by n
 *            (search)
 * Range:     u8 n <= 10, u16 n <= 85, u32 n <= 85, u64 n <= 85, u128 n <= 85,
 *            big any n
 * Validated: partial, pass, 85 terms through n = 85 (2026-11-21)
 * Helpers:   digit_sum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/digit_sum.h"

static seq_t A100800_a(idx_t n)
{
    seq_t mod = (seq_t)n;
    seq_t cur = mod + digit_sum(mod);
    for (uint64_t i = 0; i < 1000000; ++i) {
        if (cur % mod == 0)
            return cur;
        cur += digit_sum(cur);
    }
    return 0;
}

seq_t a(idx_t n)
{
    seq_t v = A100800_a(n);
    return v / (seq_t)n;
}
