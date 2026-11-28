/*
 * A268391  Numbers of the form p^A001317(k) where p is prime and k >= 0.
 * https://oeis.org/A268391
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th smallest number of the form p^e, p prime, e in
 *            A001317 = {1,3,5,15,17,51,85,...}; computed by sieving primes up
 *            to a doubling limit L, collecting all p^e <= L, and sorting
 * Range:     u8 n <= 59, u16 n <= 6559, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static int A268391_cmp(const void *x, const void *y) {
    uint64_t u = *(const uint64_t *)x, v = *(const uint64_t *)y;
    return (u > v) - (u < v);
}

seq_t a(idx_t n) {
    /* A001317 values below 64: 1, 3, 5, 15, 17, 51 */
    static const int exps[6] = {1, 3, 5, 15, 17, 51};
    uint64_t L = 16;
    for (;;) {
        unsigned char *comp = (unsigned char *)calloc((size_t)(L + 1), 1);
        size_t cap = 1024, cnt = 0;
        uint64_t *vals = (uint64_t *)malloc(cap * sizeof(uint64_t));
        for (uint64_t p = 2; p <= L; p++) {
            if (comp[p]) continue;
            if (p * p <= L) {
                for (uint64_t m = p * p; m <= L; m += p) comp[m] = 1;
            }
            for (int i = 0; i < 6; i++) {
                uint64_t v = 1;
                int ok = 1;
                for (int j = 0; j < exps[i]; j++) {
                    if (v > L / p) { ok = 0; break; }
                    v *= p;
                }
                if (!ok) break;
                if (cnt == cap) {
                    cap *= 2;
                    vals = (uint64_t *)realloc(vals, cap * sizeof(uint64_t));
                }
                vals[cnt++] = v;
            }
        }
        if ((uint64_t)cnt >= (uint64_t)n) {
            qsort(vals, cnt, sizeof(uint64_t), A268391_cmp);
            uint64_t r = vals[(size_t)(n - 1)];
            free(vals);
            free(comp);
            return (seq_t)r;
        }
        free(vals);
        free(comp);
        L *= 2;
    }
}
