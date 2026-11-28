/*
 * A169981  Positions of records in A175432.
 * https://oeis.org/A169981
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th smallest m such that sigma(m) = 2^j with j a sum of
 *            distinct Mersenne-prime exponents (m = product of (2^p-1) over
 *            distinct Mersenne primes, minimal m per j, j = 0, 2, 3, 5, 7,
 *            ...); computed by a min-product knapsack over the known Mersenne
 *            exponents
 * Range:     u8 n <= 6, u16 n <= 13, u32 n <= 29, u64 n <= 61, u128 n <= 125,
 *            big any n
 * Validated: full, pass, 466 terms through n = 466 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"

static const unsigned A169981_mers[] = {
    2, 3, 5, 7, 13, 17, 19, 31, 61, 89, 107, 127, 521, 607, 1279, 2203,
    2281, 3217, 4253, 4423, 9689, 9941
};

seq_t a(idx_t n)
{
    if (n < 1)
        return 0;
    size_t nm = sizeof(A169981_mers) / sizeof(A169981_mers[0]);
    size_t J = 64;
    for (;;) {
        seq_t *val = mem_new(seq_t, J + 1);
        unsigned char *reach = (unsigned char *)calloc(J + 1, 1);
        reach[0] = 1;
        val[0] = 1;
        for (size_t i = 0; i < nm; ++i) {
            size_t p = A169981_mers[i];
            if (p > J)
                break;
            seq_t M = 1;
            for (size_t k = 0; k < p; ++k)
                M = M * 2;
            M = M - 1;
            for (size_t s = J; s >= p; --s) {
                if (reach[s - p]) {
                    seq_t cand = val[s - p] * M;
                    if (!reach[s] || cand < val[s]) {
                        reach[s] = 1;
                        val[s] = cand;
                    }
                }
            }
        }
        idx_t cnt = 0;
        seq_t result = 0;
        bool found = false;
        for (size_t s = 0; s <= J; ++s) {
            if (reach[s]) {
                ++cnt;
                if (cnt == n) {
                    result = val[s];
                    found = true;
                    break;
                }
            }
        }
        mem_free(val);
        free(reach);
        if (found)
            return result;
        if (J > 20000)
            return 0;
        J *= 2;
    }
}
