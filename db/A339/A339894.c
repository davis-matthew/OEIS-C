/*
 * A339894  a(n) = A000523(A122111(n)).
 * https://oeis.org/A339894
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000523(A122111(n)) = floor(log_2(A122111(n)));
 *            A122111(n) is built as an exact multi-limb product (conjugate
 *            partition of prime indices), then its bit length is taken
 * Range:     u8 n <= 1618, u16 n <= 16384, u32 n <= 16384, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   factor_u64, nth_prime, prime_pi_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/factor_u64.h"
#include "../utils/prime_pi_u64.h"
#include "../utils/nth_prime.h"

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)0;

    uint64_t pr[64];
    uint64_t ex[64];
    size_t pcnt = 0;
    factor_u64((uint64_t)n, pr, ex, &pcnt);
    if (pcnt == 0) return (seq_t)0;

    uint64_t ix[64];
    uint64_t ee[64];
    for (size_t i = 0; i < pcnt; ++i) {
        ix[i] = prime_pi_u64(pr[i]);
        ee[i] = ex[i];
    }
    /* insertion sort by prime index */
    for (size_t i = 1; i < pcnt; ++i) {
        uint64_t ki = ix[i], ke = ee[i];
        size_t j = i;
        while (j > 0 && ix[j - 1] > ki) {
            ix[j] = ix[j - 1];
            ee[j] = ee[j - 1];
            --j;
        }
        ix[j] = ki;
        ee[j] = ke;
    }

    uint64_t total = 0;
    for (size_t i = 0; i < pcnt; ++i) total += ee[i];

    uint64_t maxidx = ix[pcnt - 1];
    size_t cap = (size_t)((maxidx * 9) / 32 + 4);
    uint32_t *limb = (uint32_t *)calloc(cap, sizeof(uint32_t));
    if (!limb) abort();
    size_t len = 1;
    limb[0] = 1;

    uint64_t remaining = total;
    uint64_t last = 1;
    for (size_t i = 0; i < pcnt; ++i) {
        uint64_t length = ix[i] - last + 1;
        uint64_t pv = nth_prime((idx_t)remaining);
        for (uint64_t t = 0; t < length; ++t) {
            uint64_t carry = 0;
            for (size_t k = 0; k < len; ++k) {
                uint64_t v = (uint64_t)limb[k] * pv + carry;
                limb[k] = (uint32_t)v;
                carry = v >> 32;
            }
            if (carry) {
                if (len >= cap) {
                    cap *= 2;
                    limb = (uint32_t *)realloc(limb, cap * sizeof(uint32_t));
                    if (!limb) abort();
                }
                limb[len++] = (uint32_t)carry;
            }
        }
        remaining -= ee[i];
        last = ix[i] + 1;
    }

    uint32_t top = limb[len - 1];
    unsigned bits = 0;
    while (top) { ++bits; top >>= 1; }
    uint64_t res = (uint64_t)(len - 1) * 32 + bits - 1;
    free(limb);
    return (seq_t)res;
}
