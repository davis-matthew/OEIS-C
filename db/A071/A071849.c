/*
 * A071849  Numbers k such that A245788(k) > prime(k).
 * https://oeis.org/A071849
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, easy, nonn
 * Formula:   a(n) = n-th k such that k*A000120(k) > prime(k); computed by a
 *            sieve search
 * Range:     u8 n <= 35, u16 n <= 1741, u32 n <= 8191, u64 n <= 7949,
 *            u128 n <= 8269, big n <= 8414
 * Validated: full, timeout, 8414 terms through n = 8414 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

seq_t a(idx_t n)
{
    uint64_t L = 1u << 16;
    for (;;) {
        unsigned char *comp = (unsigned char *)calloc((size_t)(L + 1), 1);
        if (!comp) return 0;
        uint64_t k = 0;
        idx_t found = 0;
        for (uint64_t i = 2; i <= L; i++) {
            if (comp[i]) continue;
            if (i <= L / i) {
                for (uint64_t j = i * i; j <= L; j += i) comp[j] = 1;
            }
            k++;
            uint64_t x = k;
            uint64_t pc = 0;
            while (x) { x &= x - 1; pc++; }
            if (k * pc > i) {
                found++;
                if (found == n) {
                    free(comp);
                    return (seq_t)k;
                }
            }
        }
        free(comp);
        L *= 4;
    }
}
