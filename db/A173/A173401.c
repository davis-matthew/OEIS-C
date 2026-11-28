/*
 * A173401  Numbers k such that A075526(k-1) = A054546(k).
 * https://oeis.org/A173401
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, less
 * Formula:   a(n) = n-th k with A075526(k-1) = A054546(k); computed by a
 *            sieve search over k, where A075526(k-1) = prime(k)-prime(k-1) (1
 *            for k=1) and A054546(k) = difference of consecutive nonprimes
 *            (including 0 and 1)
 * Range:     u8 n <= 19, u16 n <= 53, u32 n <= 53, u64 n <= 53, u128 n <= 53,
 *            big any n
 * Validated: partial, pass, 53 terms through n = 53 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static seq_t A173401_search(idx_t n)
{
    size_t L = 4096;
    for (;;) {
        unsigned char *comp = (unsigned char *)calloc(L + 1, 1);
        uint32_t *pr = (uint32_t *)malloc((L + 1) * sizeof(uint32_t));
        uint32_t *np = (uint32_t *)malloc((L + 2) * sizeof(uint32_t));
        size_t pc = 0, nc = 0;
        np[nc++] = 0;
        np[nc++] = 1;
        for (size_t i = 2; i <= L; ++i) {
            if (!comp[i]) {
                pr[pc++] = (uint32_t)i;
                for (size_t j = i * i; j <= L; j += i) comp[j] = 1;
            } else {
                np[nc++] = (uint32_t)i;
            }
        }
        idx_t count = 0;
        seq_t result = 0;
        bool found = false;
        /* need k <= pc and k < nc */
        for (size_t k = 1; k <= pc && k < nc; ++k) {
            uint32_t g = (k == 1) ? 1u : (pr[k - 1] - pr[k - 2]);
            uint32_t d = np[k] - np[k - 1];
            if (g == d) {
                ++count;
                if (count == n) { result = (seq_t)k; found = true; break; }
            }
        }
        free(comp); free(pr); free(np);
        if (found) return result;
        L *= 2;
    }
}

seq_t a(idx_t n)
{
    return A173401_search(n);
}
