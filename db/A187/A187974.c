/*
 * A187974  Positions of 1 in A187972; complement of A187973.
 * https://oeis.org/A187974
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 with A187972(k) = 1, where A187972(k) =
 *            floor((k+4)*sqrt(2)) - floor(k*sqrt(2)) - 5; found by a linear
 *            scan
 * Range:     u8 n <= 168, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   isqrt_u128_to_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include "../utils/isqrt_u128_to_seq.h"

static seq_t A187972_a(idx_t n)
{
    if (n == 0)
        return 0;
    idx_t n4 = n + 4;
    unsigned __int128 n2 = (unsigned __int128) n * n;
    seq_t t1 = isqrt_u128_to_seq((unsigned __int128)2 * n2);
    unsigned __int128 n4_2 = (unsigned __int128) n4 * n4;
    seq_t t2 = isqrt_u128_to_seq((unsigned __int128)2 * n4_2);
    return (seq_t)(t2 - t1 - 5);
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t k = 0;
    if (n == 0)
        return 0;
    while (count < n)
    {
        k++;
        if (A187972_a(k) == 1)
            count++;
    }
    return (seq_t)k;
}
