/*
 * A064697  Numbers k such that A064696(k) = k-1.
 * https://oeis.org/A064697
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search: a(n) = n-th k >= 1 such that the least s > 0 with k |
 *            k(s) is s = k-1, where k(s) is k with s zeros inserted between
 *            each pair of adjacent digits (k(s) = Sum_i d_i * 10^((s+1)*i));
 *            tested by scanning s modulo k
 * Range:     u8 n <= 9, u16 n <= 46, u32 n <= 46, u64 n <= 46, u128 n <= 46,
 *            big any n
 * Validated: partial, pass, 46 terms through n = 46 (2026-11-21)
 * Helpers:   mulmod
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mulmod.h"

/* true iff the smallest s>0 with k | k(s) equals k-1 */
static bool A064697_test(uint64_t k)
{
    if (k < 2) return false;
    uint8_t digits[24];
    unsigned int len = 0;
    uint64_t tmp = k;
    while (tmp > 0) {
        digits[len++] = (uint8_t)(tmp % 10);
        tmp /= 10;
    }
    /* digits[] is least significant first; Horner from most significant */
    uint64_t pw = 10 % k;               /* will hold 10^(s+1) mod k */
    for (uint64_t s = 1; s <= k - 1; ++s) {
        pw = mulmod(pw, 10, k);
        uint64_t val = 0;
        for (unsigned int i = len; i-- > 0;) {
            val = mulmod(val, pw, k);
            val = (val + digits[i]) % k;
        }
        if (val == 0) return s == k - 1;
    }
    return false;
}

static uint64_t *A064697_terms = NULL;
static size_t A064697_cnt = 0, A064697_cap = 0;
static uint64_t A064697_next = 1;

seq_t a(idx_t n)
{
    while (A064697_cnt < (size_t)n) {
        uint64_t k = A064697_next++;
        if (A064697_test(k)) {
            if (A064697_cnt == A064697_cap) {
                A064697_cap = A064697_cap ? A064697_cap * 2 : 64;
                A064697_terms = (uint64_t *)realloc(A064697_terms, A064697_cap * sizeof(uint64_t));
            }
            A064697_terms[A064697_cnt++] = k;
        }
    }
    return (seq_t)A064697_terms[n - 1];
}
