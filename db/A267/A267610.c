/*
 * A267610  Total number of OFF (white) cells after n iterations of the "Rule
 *          182" elementary cellular automaton starting with a single ON
 *          (black) cell.
 * https://oeis.org/A267610
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = A006046(n+2) - (2n+3), where A006046(m) = Sum_{i=0..m-1}
 *            2^wt(i)
 * Range:     u8 n <= 43, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t sum = 0;
    for (idx_t i = 0; i < n + 2; ++i) {
        unsigned int pc = __builtin_popcountll((unsigned long long)i);
        sum += (seq_t)1 << pc;
    }
    return sum - ((seq_t)2 * (seq_t)n + 3);
}
