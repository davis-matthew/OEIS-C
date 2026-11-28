/*
 * A140783  Digit sum of A091137(n).
 * https://oeis.org/A140783
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A007953(A091137(n)), where A091137(n) = Product_{p prime,
 *            2 <= p <= n+1} p^floor(n/(p-1)); the product is formed exactly
 *            in base 10^9 limbs, then its decimal digits are summed
 * Range:     u8 n <= 47, u16 n <= 59, u32 n <= 59, u64 n <= 59, u128 n <= 59,
 *            big any n
 * Validated: partial, pass, 60 terms through n = 59 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#define LIMB_BASE 1000000000ULL

static void A140783_mul_small(uint32_t **limbs, size_t *len, size_t *cap, uint64_t m)
{
    uint64_t carry = 0;
    for (size_t i = 0; i < *len; ++i) {
        uint64_t cur = (uint64_t)(*limbs)[i] * m + carry;
        (*limbs)[i] = (uint32_t)(cur % LIMB_BASE);
        carry = cur / LIMB_BASE;
    }
    while (carry > 0) {
        if (*len == *cap) {
            size_t ncap = (*cap) * 2;
            *limbs = (uint32_t *)realloc(*limbs, ncap * sizeof(uint32_t));
            *cap = ncap;
        }
        (*limbs)[(*len)++] = (uint32_t)(carry % LIMB_BASE);
        carry /= LIMB_BASE;
    }
}

seq_t a(idx_t n)
{
    size_t cap = 16, len = 1;
    uint32_t *limbs = (uint32_t *)malloc(cap * sizeof(uint32_t));
    limbs[0] = 1;

    idx_t limit = n + 1;
    if (n > 0) {
        char *comp = (char *)calloc((size_t)limit + 1, 1);
        uint64_t acc = 1;
        for (idx_t p = 2; p <= limit; ++p) {
            if (comp[p]) continue;
            for (idx_t q = p * p; q <= limit; q += p) comp[q] = 1;
            idx_t e = n / (p - 1);
            for (idx_t k = 0; k < e; ++k) {
                if (acc * (uint64_t)p > 0xFFFFFFFFULL) {
                    A140783_mul_small(&limbs, &len, &cap, acc);
                    acc = 1;
                }
                acc *= (uint64_t)p;
            }
        }
        if (acc > 1) A140783_mul_small(&limbs, &len, &cap, acc);
        free(comp);
    }

    seq_t sum = 0;
    for (size_t i = 0; i < len; ++i) {
        uint32_t v = limbs[i];
        while (v > 0) {
            sum += (seq_t)(v % 10);
            v /= 10;
        }
    }
    free(limbs);
    return sum;
}
