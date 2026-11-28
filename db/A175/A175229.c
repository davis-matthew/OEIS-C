/*
 * A175229  Delete sequence of step 4 of sieve from A175227.
 * https://oeis.org/A175229
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   sieve -- a(n) is the n-th number deleted at step 4: among
 *            nonprimes, drop every 2nd one >2, then the 3rd, 6th, 9th, ...
 *            survivor >3 is a term
 * Range:     u8 n <= 26, u16 n <= 26, u32 n <= 26, u64 n <= 26, u128 n <= 26,
 *            big any n
 * Validated: partial, pass, 26 terms through n = 26 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

seq_t a(idx_t n)
{
    uint64_t target = (uint64_t)n;
    uint64_t limit = 16 * target + 64;
    if (n == 0) return (seq_t)0;
    for (;;) {
        size_t cap = (size_t)limit + 1;
        bool *comp = (bool *)calloc(cap, sizeof(bool));
        if (!comp) return (seq_t)0;
        for (size_t i = 2; i * i < cap; ++i)
            if (!comp[i])
                for (size_t j = i * i; j < cap; j += i) comp[j] = true;
        uint64_t c2 = 0, c3 = 0, found = 0;
        for (size_t m = 1; m < cap; ++m) {
            if (m >= 2 && !comp[m]) continue;   /* prime */
            if (m <= 2) continue;               /* only 1 here, kept */
            ++c2;
            if (c2 % 2 == 0) continue;          /* deleted at step 3 */
            if (m <= 3) continue;
            ++c3;
            if (c3 % 3 == 0) {
                ++found;
                if (found == target) {
                    free(comp);
                    return (seq_t)m;
                }
            }
        }
        free(comp);
        limit *= 2;
    }
}
