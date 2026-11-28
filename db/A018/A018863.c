/*
 * A018863  Smallest power of 6 that begins with n.
 * https://oeis.org/A018863
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = 6^e for the least e >= 0 whose decimal expansion of
 *            6^e starts with that of n; 6^e is built exactly in base 10^9
 * Range:     u8 n <= 3, u16 n <= 4, u32 n <= 4, u64 n <= 4, u128 n <= 4,
 *            big any n
 * Validated: full, pass, 279 terms through n = 279 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Smallest e >= 0 such that the decimal expansion of B^e starts with that of
   n, found exactly: B^e is kept as base-10^9 limbs and its leading digits are
   compared as text. Only the answer is formed in seq_t. (The old code used
   floating logarithms and accepted 6^1 for n = 60, whose window it matched
   to within rounding, ignoring that 6 has fewer digits than 60.) */
#define A018863_B 6

static seq_t A018863_first(uint64_t n)
{
    char ns[24], top[40];
    size_t d, cap = 16, len = 1, e = 0;
    uint32_t *L = (uint32_t *)malloc(cap * sizeof(uint32_t));
    if (!L) exit(EXIT_FAILURE);
    d = (size_t)snprintf(ns, sizeof ns, "%llu", (unsigned long long)n);
    L[0] = 1;
    for (;;) {
        /* leading digits: the top limb, then 9 digits from each limb below */
        size_t k, have = (size_t)snprintf(top, sizeof top, "%u", (unsigned)L[len - 1]);
        size_t ndig = have + 9 * (len - 1);
        for (k = len - 1; k > 0 && have < d; k--)
            have += (size_t)snprintf(top + have, sizeof top - have, "%09u", (unsigned)L[k - 1]);
        if (ndig >= d && strncmp(top, ns, d) == 0) {
            seq_t r = 1;
            size_t i;
            free(L);
            for (i = 0; i < e; i++) r *= (seq_t)A018863_B;
            return r;
        }
        {   /* L *= B */
            uint64_t carry = 0;
            size_t i;
            for (i = 0; i < len; i++) {
                uint64_t v = (uint64_t)L[i] * A018863_B + carry;
                L[i] = (uint32_t)(v % 1000000000u);
                carry = v / 1000000000u;
            }
            if (carry) {
                if (len == cap) {
                    cap *= 2;
                    L = (uint32_t *)realloc(L, cap * sizeof(uint32_t));
                    if (!L) exit(EXIT_FAILURE);
                }
                L[len++] = (uint32_t)carry;
            }
        }
        e++;
    }
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    return A018863_first((uint64_t)n);
}
