/*
 * A159970  Lodumo_5 of A102370 (sloping binary numbers) .
 * https://oeis.org/A159970
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn, less, base
 * Formula:   a(n) = (s(n) mod 5) + 5*#{m<n : s(m) == s(n) (mod 5)}, where s =
 *            A102370 (Lodumo_5 transform)
 * Range:     u8 n <= 67, u16 n <= 67, u32 n <= 67, u64 n <= 67, u128 n <= 67,
 *            big any n
 * Validated: partial, pass, 68 terms through n = 67 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A159970_s(uint64_t n)
{
    uint64_t result = n;
    for (uint64_t k = 1; k < 64; ++k)
    {
        uint64_t pw = 1ULL << k;
        if (((n + k) & (pw - 1)) == 0)
            result += pw;
    }
    return result;
}

seq_t a(idx_t n)
{
    unsigned r = (unsigned)(A159970_s((uint64_t)n) % 5);
    uint64_t cnt = 0;
    for (uint64_t m = 0; m < (uint64_t)n; ++m)
    {
        if ((unsigned)(A159970_s(m) % 5) == r)
            ++cnt;
    }
    return (seq_t)r + (seq_t)5 * (seq_t)cnt;
}
