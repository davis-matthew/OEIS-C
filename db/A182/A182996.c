/*
 * A182996  Numbers congruent to 2 (mod 4) that are not in A182991.
 * https://oeis.org/A182996
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search: a(n) is the n-th k == 2 (mod 4) whose divisors do not
 *            alternate odd, even, odd, even, ... (not in A182991)
 * Range:     u8 n <= 10, u16 n <= 52, u32 n <= 52, u64 n <= 52, u128 n <= 52,
 *            big any n
 * Validated: partial, pass, 52 terms through n = 52 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A182996_alt(uint64_t x)
{
    bool prev_odd = false;
    bool first = true;
    for (uint64_t d = 1; d <= x; ++d) {
        if (x % d == 0) {
            bool cur = (d & 1) != 0;
            if (!first && cur == prev_odd)
                return false;
            prev_odd = cur;
            first = false;
        }
    }
    return true;
}

seq_t a(idx_t n)
{
    idx_t found = 0;
    for (uint64_t c = 2; ; c += 4) {
        if (!A182996_alt(c)) {
            ++found;
            if (found == n)
                return (seq_t)c;
        }
    }
}
