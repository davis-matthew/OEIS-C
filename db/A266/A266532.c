/*
 * A266532  Total number of Y-toothpicks after n-th stage in the "outward"
 *          version of the cellular automaton of A160120.
 * https://oeis.org/A266532
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 0; a(n) = 1 + 3*Sum_{k=1..n-1} (2^popcount(k) - 1) for n
 *            >= 1
 * Range:     u8 n <= 21, u16 n <= 67, u32 n <= 67, u64 n <= 67, u128 n <= 67,
 *            big any n
 * Validated: partial, pass, 68 terms through n = 67 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    seq_t sum = 0;
    for (idx_t k = 1; k + 1 <= n; ++k) {
        unsigned pc = (unsigned)__builtin_popcountll((unsigned long long)k);
        sum += ((seq_t)1 << pc) - 1;
    }
    return (seq_t)1 + (seq_t)3 * sum;
}
