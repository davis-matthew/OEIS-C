/*
 * A175230  Remaining sequence of step 4 of sieve from A175227.
 * https://oeis.org/A175230
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   sieve: take nonprimes, delete every 2nd term >2, then every 3rd
 *            remaining term >3; a(n) = n-th survivor
 * Range:     u8 n <= 41, u16 n <= 41, u32 n <= 41, u64 n <= 41, u128 n <= 41,
 *            big any n
 * Validated: partial, pass, 41 terms through n = 41 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    size_t limit = (size_t)n * 4 + 100;
    for (;;) {
        size_t cap = limit + 1;
        bool *comp = (bool *)calloc(cap, sizeof(bool));
        if (!comp) return (seq_t)0;
        for (size_t i = 2; i * i < cap; ++i) {
            if (!comp[i]) {
                for (size_t j = i * i; j < cap; j += i) comp[j] = true;
            }
        }
        size_t c2 = 0, c3 = 0;
        idx_t count = 0;
        for (size_t i = 1; i < cap; ++i) {
            if (i >= 2 && !comp[i]) continue; /* prime */
            if (i > 2) {
                ++c2;
                if (c2 % 2 == 0) continue;
            }
            if (i > 3) {
                ++c3;
                if (c3 % 3 == 0) continue;
            }
            ++count;
            if (count == n) {
                free(comp);
                return (seq_t)i;
            }
        }
        free(comp);
        limit *= 2;
    }
}
