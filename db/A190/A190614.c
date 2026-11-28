/*
 * A190614  Values of n where A190613(n) < 0.
 * https://oeis.org/A190614
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with A190613(m) < 0, where A190613(m) =
 *            Sum_{k=1..m} (-1)^(m-floor(m/k))*floor(m/k); found by scanning m
 *            upward (O(sqrt m) per m) and caching the hits
 * Range:     u8 n <= 21, u16 n <= 57, u32 n <= 57, u64 n <= 57, u128 n <= 57,
 *            big any n
 * Validated: partial, pass, 57 terms through n = 57 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static long long A190614_val(uint64_t m)
{
    long long s = 0;
    uint64_t k = 1;
    while (k <= m)
    {
        uint64_t q = m / k;
        uint64_t k2 = m / q;
        long long t = (long long)(q * (k2 - k + 1));
        if ((m - q) & 1)
            s -= t;
        else
            s += t;
        k = k2 + 1;
    }
    return s;
}

seq_t a(idx_t n)
{
    static uint64_t *found = 0;
    static uint64_t cnt = 0, cap = 0, scanned = 0;
    while (cnt < (uint64_t)n)
    {
        scanned++;
        if (A190614_val(scanned) < 0)
        {
            if (cnt == cap)
            {
                cap = cap ? cap * 2 : 1024;
                found = (uint64_t *)realloc(found, cap * sizeof(uint64_t));
            }
            found[cnt++] = scanned;
        }
    }
    return (seq_t)found[n - 1];
}
