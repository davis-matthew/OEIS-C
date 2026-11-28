/*
 * A128755  Inverse of A128754.
 * https://oeis.org/A128755
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of n in the permutation A128754, i.e. the
 *            inverse permutation. Computed by tracking where n travels
 *            through the sequential swaps (position i with position i-g,
 *            g=prime(i+1)-prime(i)-1)
 * Range:     u8 n <= 223, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

seq_t a(idx_t n)
{
    uint64_t L = 4096 + 40 * (uint64_t)n;
    for (;;) {
        unsigned char *sv = (unsigned char *)calloc((size_t)(L + 1), 1);
        if (!sv) return 0;
        for (uint64_t p = 2; p * p <= L; ++p)
            if (!sv[p])
                for (uint64_t k = p * p; k <= L; k += p) sv[k] = 1;
        size_t cnt = 0;
        for (uint64_t p = 2; p <= L; ++p) if (!sv[p]) ++cnt;
        uint32_t *pr = (uint32_t *)malloc(sizeof(uint32_t) * (cnt + 1));
        if (!pr) { free(sv); return 0; }
        size_t c = 0;
        for (uint64_t p = 2; p <= L; ++p) if (!sv[p]) pr[c++] = (uint32_t)p;
        free(sv);

        uint64_t pos = (uint64_t)n;
        bool done = false;
        for (uint64_t i = 1; i + 1 <= c; ++i) {
            if (i > pos + 3000) { done = true; break; }
            uint64_t g = (uint64_t)pr[i] - (uint64_t)pr[i - 1] - 1;
            uint64_t j = i - g;
            if (pos == i) pos = j;
            else if (pos == j) pos = i;
        }
        free(pr);
        if (done) return (seq_t)pos;
        L *= 2;
    }
}
