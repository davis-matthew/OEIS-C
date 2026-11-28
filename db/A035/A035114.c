/*
 * A035114  Values of phi(n) corresponding to A035113.
 * https://oeis.org/A035114
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = phi(A035113(n)); computed by sieving phi up to a bound L,
 *            sorting phi(m) over m != 2 (mod 4), and taking the n-th smallest
 *            (L doubled until the answer v satisfies 10*v <= L, so no larger
 *            m can have phi(m) <= v)
 * Range:     u8 n <= 328, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static int A035114_cmp(const void *x, const void *y)
{
    uint64_t p = *(const uint64_t *)x;
    uint64_t q = *(const uint64_t *)y;
    return (p > q) - (p < q);
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    uint64_t limit = 64;
    while (1) {
        size_t sz = (size_t)limit + 1;
        uint64_t *phi = (uint64_t *)malloc(sz * sizeof(uint64_t));
        uint64_t *vals = (uint64_t *)malloc(sz * sizeof(uint64_t));
        if (!phi || !vals) { free(phi); free(vals); return 0; }
        for (uint64_t i = 0; i <= limit; ++i) phi[i] = i;
        for (uint64_t i = 2; i <= limit; ++i) {
            if (phi[i] == i) {
                for (uint64_t j = i; j <= limit; j += i)
                    phi[j] -= phi[j] / i;
            }
        }
        size_t cnt = 0;
        for (uint64_t i = 1; i <= limit; ++i)
            if ((i & 3u) != 2u) vals[cnt++] = phi[i];
        qsort(vals, cnt, sizeof(uint64_t), A035114_cmp);
        bool ok = false;
        uint64_t v = 0;
        if ((uint64_t)n <= cnt) {
            v = vals[(size_t)(n - 1)];
            if (v * 10 <= limit) ok = true;
        }
        free(phi);
        free(vals);
        if (ok) return (seq_t)v;
        limit <<= 1;
    }
}
