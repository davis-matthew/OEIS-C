/*
 * A103585  Consider numbers k such that (A102370(k)-k)/2 = 1; read them mod 4
 *          to get the sequence.
 * https://oeis.org/A103585
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = k_n mod 4, where k_n is the n-th number k with
 *            (A102370(k)-k)/2 = 1, i.e. k odd and no j>=2 with k+j == 0 (mod
 *            2^j). Computed by a linear search
 * Range:     u8 n <= 99, u16 n <= 99, u32 n <= 99, u64 n <= 99, u128 n <= 99,
 *            big any n
 * Validated: partial, pass, 99 terms through n = 99 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A103585_good(uint64_t k)
{
    if ((k & 1) == 0) return 0;              /* need j=1 term: k+1 even */
    for (unsigned j = 2; j < 63; ++j)
    {
        uint64_t p = 1ULL << j;
        if (p > k + j) break;                /* no further j can divide */
        if (((k + j) & (p - 1)) == 0) return 0;
    }
    return 1;
}

seq_t a(idx_t n)
{
    uint64_t count = 0;
    for (uint64_t k = 1;; k += 2)
    {
        if (A103585_good(k))
        {
            ++count;
            if (count == (uint64_t)n) return (seq_t)(k & 3);
        }
    }
}
