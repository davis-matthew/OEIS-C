/*
 * A103584  Numbers in A103543 not congruent to 3 mod 4.
 * https://oeis.org/A103584
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th number of the form j*2^(4k-2) - k (k>=2, j>=1) that
 *            is not == 3 (mod 4); found by increasing search
 * Range:     u8 n <= 4, u16 n <= 45, u32 n <= 45, u64 n <= 45, u128 n <= 45,
 *            big any n
 * Validated: partial, pass, 45 terms through n = 45 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)0;

    idx_t count = 0;
    for (uint64_t x = 62; ; ++x)
    {
        if ((x & 3) == 3)
            continue;
        int keep = 0;
        unsigned __int128 pw = ((unsigned __int128)1) << 6;
        for (unsigned k = 2; ; ++k)
        {
            unsigned __int128 val = (unsigned __int128)x + k;
            if (pw > val)
                break;
            if (val % pw == 0)
            {
                keep = 1;
                break;
            }
            pw <<= 4;
        }
        if (keep)
        {
            ++count;
            if (count == n)
                return (seq_t)x;
        }
    }
}
