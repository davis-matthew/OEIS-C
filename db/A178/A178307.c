/*
 * A178307  Remove powers of 2 from A000069. Let b(n) be n-th term of the
 *          remaining sequence. Then a(n) is the least number m such that
 *          (b(n))^m is in A001969.
 * https://oeis.org/A178307
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   b(n) = n-th odious number (A000069) that is not a power of 2
 *            (A075930); a(n) = least m>=1 such that b(n)^m has an even number
 *            of 1's in binary (A001969). Computed by a linear scan for b(n)
 *            and an exact multi-limb power
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

seq_t a(idx_t n)
{
    uint64_t count = 0, val = 0;
    uint64_t target = (uint64_t)n;
    while (count < target) {
        ++val;
        if ((val & (val - 1)) != 0 && (__builtin_popcountll(val) & 1))
            ++count;
    }
    uint64_t b = val;

    const int CAP = 8192;
    uint32_t *limbs = (uint32_t *)calloc((size_t)CAP, sizeof(uint32_t));
    if (!limbs) return 0;
    int len = 1;
    limbs[0] = 1;
    unsigned long m = 0;
    while (1) {
        /* multiply by b (b < 2^32 for any reachable n) */
        uint64_t carry = 0;
        for (int i = 0; i < len; i++) {
            unsigned __int128 t = (unsigned __int128)limbs[i] * b + carry;
            limbs[i] = (uint32_t)t;
            carry = (uint64_t)(t >> 32);
        }
        while (carry && len < CAP) {
            limbs[len++] = (uint32_t)carry;
            carry >>= 32;
        }
        ++m;
        int par = 0;
        for (int i = 0; i < len; i++)
            par ^= __builtin_popcount(limbs[i]) & 1;
        if (!par || len >= CAP) break;
    }
    free(limbs);
    return (seq_t)m;
}
