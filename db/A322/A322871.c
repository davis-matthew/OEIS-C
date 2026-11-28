/*
 * A322871  Ordinal transform of A060681, where A060681(n) = n - A032742(n).
 * https://oeis.org/A322871
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of k <= n with b(k) = b(n), where b(k) = k -
 *            k/spf(k) (A060681), b(1)=0; ordinal transform computed by direct
 *            counting
 * Range:     u8 n <= 65537, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A322871_b(uint64_t m)
{
    if (m <= 1)
        return 0;
    uint64_t spf = m;
    if ((m & 1) == 0)
        spf = 2;
    else
    {
        for (uint64_t d = 3; d <= m / d; d += 2)
        {
            if ((m % d) == 0)
            {
                spf = d;
                break;
            }
        }
    }
    return m - m / spf;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    uint64_t target = A322871_b(N);
    uint64_t count = 0;
    for (uint64_t k = 1; k <= N; k++)
    {
        /* b(k) <= k-1 < target means no match possible when k - 1 < target */
        if (k < target)
            continue;
        if (A322871_b(k) == target)
            count++;
    }
    return (seq_t)count;
}
