/*
 * A151950  a(n) = A151949(n)/9.
 * https://oeis.org/A151950
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base, look
 * Formula:   a(n) = A151949(n)/9, where A151949(n) = (digits of n sorted
 *            descending) - (digits of n sorted ascending)
 * Range:     u8 n <= 102, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static seq_t A151949_a(idx_t n)
{
    unsigned int cnt[10] = {0};
    idx_t t = n;
    if (t == 0)
        cnt[0] = 1;
    else {
        while (t > 0) {
            cnt[(unsigned int)(t % 10)]++;
            t /= 10;
        }
    }

    seq_t asc = 0;
    for (int d = 0; d <= 9; ++d)
        for (unsigned int k = 0; k < cnt[d]; ++k)
            asc = asc * 10 + (seq_t)d;

    seq_t desc = 0;
    for (int d = 9; d >= 0; --d)
        for (unsigned int k = 0; k < cnt[d]; ++k)
            desc = desc * 10 + (seq_t)d;

    return desc - asc;
}

seq_t a(idx_t n)
{
    return A151949_a(n) / 9;
}
