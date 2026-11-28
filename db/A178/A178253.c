/*
 * A178253  a(n) is the least positive integer m such that (A001969(n))^m is
 *          in A000069.
 * https://oeis.org/A178253
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = least m>=1 with popcount(A001969(n)^m) odd; computed by
 *            search using multi-limb powers (A001969(n)=2n-1 if popcount(n-1)
 *            odd else 2n-2; powers of 2 stripped, since they don't change
 *            popcount)
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 9999 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

seq_t a(idx_t n)
{
    uint64_t nn = (uint64_t)n;
    int pc = __builtin_popcountll(nn - 1);
    uint64_t k = nn * 2 - ((pc & 1) ? 1 : 2);
    if (k == 0) return 0;
    while ((k & 1) == 0) k >>= 1;

    static uint32_t limb[2048];
    size_t len = 1;
    limb[0] = 1;
    for (int m = 1; m < 1000; m++) {
        unsigned __int128 carry = 0;
        for (size_t i = 0; i < len; i++) {
            unsigned __int128 t = (unsigned __int128)limb[i] * k + carry;
            limb[i] = (uint32_t)t;
            carry = t >> 32;
        }
        while (carry) {
            if (len >= 2048) return 0;
            limb[len++] = (uint32_t)carry;
            carry >>= 32;
        }
        unsigned par = 0;
        for (size_t i = 0; i < len; i++)
            par ^= (unsigned)(__builtin_popcount(limb[i]) & 1);
        if (par) return (seq_t)m;
    }
    return 0;
}
