/*
 * A135145  Values of m where A020482(m) != A060308(m-1).
 * https://oeis.org/A135145
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m with A020482(m) != A060308(m-1); with p = largest
 *            prime <= 2m-2, this holds iff 2m-p is not prime (sieve search)
 * Range:     u8 n <= 23, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

seq_t a(idx_t n) {
    if (n < 1) return (seq_t)0;
    idx_t L = 4096 + 64 * n;
    for (;;) {
        uint8_t *comp = (uint8_t *)malloc((size_t)(L + 1));
        if (!comp) exit(EXIT_FAILURE);
        memset(comp, 0, (size_t)(L + 1));
        comp[0] = 1;
        comp[1] = 1;
        for (idx_t i = 2; i <= L / i; ++i) {
            if (!comp[i]) {
                for (idx_t j = i * i; j <= L; j += i) comp[j] = 1;
            }
        }
        idx_t cur = 0, lastp = 2, count = 0;
        for (idx_t m = 2; 2 * m <= L; ++m) {
            idx_t x = 2 * m - 2;
            while (cur <= x) {
                if (cur >= 2 && !comp[cur]) lastp = cur;
                ++cur;
            }
            idx_t q = 2 * m - lastp;
            if (comp[q]) {
                ++count;
                if (count == n) {
                    free(comp);
                    return (seq_t)m;
                }
            }
        }
        free(comp);
        L *= 2;
    }
}
