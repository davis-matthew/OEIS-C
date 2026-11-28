/*
 * A185710  Final prime adjoined in the smallest term of A019518 divisible by
 *          83^n.
 * https://oeis.org/A185710
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, more
 * Formula:   a(n) = prime(k) for the least k such that 83^n divides
 *            A019518(k) (concatenation of the first k primes); found by a
 *            segmented prime sieve tracking the concatenation modulo 83^n
 * Range:     u8 none, u16 n <= 2, u32 n <= 4, u64 n <= 4, u128 n <= 4,
 *            big any n
 * Validated: partial, pass, 4 terms through n = 4 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

typedef unsigned __int128 a185710_u128;

seq_t a(idx_t n)
{
    a185710_u128 M = 1;
    for (idx_t i = 0; i < n; ++i) M *= 83;

    const uint32_t BL = 200000;
    unsigned char *bs = (unsigned char *)malloc(BL + 1);
    uint32_t *bp = (uint32_t *)malloc(sizeof(uint32_t) * 20000);
    size_t nb = 0;
    memset(bs, 0, BL + 1);
    for (uint32_t i = 3; i <= BL; i += 2) {
        if (!bs[i]) {
            if (nb < 20000) bp[nb++] = i;
            for (uint64_t j = (uint64_t)i * i; j <= BL; j += 2 * (uint64_t)i) bs[j] = 1;
        }
    }
    free(bs);

    const uint32_t S = 32768;
    unsigned char *flag = (unsigned char *)malloc(S);

    bool fast = (M <= (a185710_u128)1000000000ULL);
    uint64_t M64 = (uint64_t)M;
    uint64_t r64 = 2 % (M64 ? M64 : 1);
    a185710_u128 r128 = 2 % M;
    if (!fast) r64 = 0;
    uint64_t result = 0;

    uint64_t pw = 10;
    uint64_t lo = 3;
    bool done = false;
    while (!done) {
        uint64_t hi = lo + 2 * (uint64_t)S;
        memset(flag, 0, S);
        for (size_t k = 0; k < nb; ++k) {
            uint64_t q = bp[k];
            if (q * q >= hi) break;
            uint64_t st = q * q;
            if (st < lo) {
                st = ((lo + q - 1) / q) * q;
                if ((st & 1) == 0) st += q;
            }
            for (uint64_t j = st; j < hi; j += 2 * q) flag[(j - lo) >> 1] = 0 + 1;
        }
        for (uint32_t i = 0; i < S; ++i) {
            if (flag[i]) continue;
            uint64_t p = lo + 2 * (uint64_t)i;
            while (p >= pw) pw *= 10;
            bool zero;
            if (fast) {
                r64 = (r64 * pw + p) % M64;
                zero = (r64 == 0);
            } else {
                r128 = (r128 * pw + p) % M;
                zero = (r128 == 0);
            }
            if (zero) { result = p; done = true; break; }
        }
        lo = hi;
    }
    free(flag);
    free(bp);
    return (seq_t)result;
}
