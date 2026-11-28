/*
 * A392465  Sum of decimal digits of A101686.
 * https://oeis.org/A392465
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A007953(A101686(n)), A101686(n) = Product_{i=1..n}
 *            (i^2+1); computed with a native base-10^9 big number
 * Range:     u8 n <= 32, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

seq_t a(idx_t n)
{
    static uint32_t *limbs = NULL;      /* little-endian base 1e9 product */
    static size_t nlimbs = 0, caplimbs = 0;
    static uint32_t *sums = NULL;       /* digit sums for 0..done */
    static size_t sumcap = 0;
    static idx_t done = 0;
    static int init = 0;

    if (!init) {
        caplimbs = 16;
        limbs = (uint32_t *)malloc(caplimbs * sizeof(uint32_t));
        sumcap = 64;
        sums = (uint32_t *)malloc(sumcap * sizeof(uint32_t));
        limbs[0] = 1;
        nlimbs = 1;
        sums[0] = 1;
        done = 0;
        init = 1;
    }
    if (n <= done)
        return (seq_t)sums[n];

    if ((size_t)n + 1 > sumcap) {
        size_t ns = sumcap;
        while (ns < (size_t)n + 1) ns <<= 1;
        sums = (uint32_t *)realloc(sums, ns * sizeof(uint32_t));
        sumcap = ns;
    }

    for (idx_t i = done + 1; i <= n; ++i) {
        uint64_t m = (uint64_t)i * (uint64_t)i + 1u;
        uint64_t carry = 0;
        for (size_t k = 0; k < nlimbs; ++k) {
            uint64_t cur = (uint64_t)limbs[k] * m + carry;
            limbs[k] = (uint32_t)(cur % 1000000000u);
            carry = cur / 1000000000u;
        }
        while (carry > 0) {
            if (nlimbs == caplimbs) {
                caplimbs <<= 1;
                limbs = (uint32_t *)realloc(limbs, caplimbs * sizeof(uint32_t));
            }
            limbs[nlimbs++] = (uint32_t)(carry % 1000000000u);
            carry /= 1000000000u;
        }
        uint32_t s = 0;
        for (size_t k = 0; k < nlimbs; ++k) {
            uint32_t v = limbs[k];
            while (v > 0) {
                s += v % 10u;
                v /= 10u;
            }
        }
        sums[i] = s;
    }
    done = n;
    return (seq_t)sums[n];
}
