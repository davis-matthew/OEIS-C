/*
 * A181798  Terms of A181797 arranged in ascending order.
 * https://oeis.org/A181798
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th smallest term of b(m) = m*A048250(m) = prod_{p^e||m}
 *            (p+1)*p^e (sorted multiset); computed by sieve + sort with
 *            doubling bound
 * Range:     u8 n <= 19, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 54 terms through n = 54 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>

static int A181798_cmp(const void *x, const void *y) {
    uint64_t a = *(const uint64_t *)x, b = *(const uint64_t *)y;
    return (a > b) - (a < b);
}

seq_t a(idx_t n) {
    uint64_t X = 64;
    for (;;) {
        uint64_t M = X / 3;
        if (M < 1) M = 1;
        uint32_t *lpf = (uint32_t *)calloc((size_t)M + 1, sizeof(uint32_t));
        uint64_t *vals = (uint64_t *)malloc(((size_t)M + 1) * sizeof(uint64_t));
        size_t cnt = 0;
        for (uint64_t i = 2; i <= M; i++) {
            if (lpf[i] == 0) {
                for (uint64_t j = i; j <= M; j += i)
                    if (lpf[j] == 0) lpf[j] = (uint32_t)i;
            }
        }
        for (uint64_t m = 1; m <= M; m++) {
            uint64_t x = m, v = 1;
            while (x > 1) {
                uint64_t p = lpf[x];
                x /= p;
                v *= (p + 1) * p;
                while (x % p == 0) { x /= p; v *= p; }
            }
            if (v <= X) vals[cnt++] = v;
        }
        if ((uint64_t)cnt >= (uint64_t)n) {
            qsort(vals, cnt, sizeof(uint64_t), A181798_cmp);
            uint64_t r = vals[(size_t)(n - 1)];
            free(lpf);
            free(vals);
            return (seq_t)r;
        }
        free(lpf);
        free(vals);
        X *= 2;
    }
}
