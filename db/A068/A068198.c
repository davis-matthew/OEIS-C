/*
 * A068198  Duplicate of A064899.
 * https://oeis.org/A068198
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   search - a(n) = n-th number p*q with p < q primes and p | (q-1)
 * Range:     i8 n <= 22, i16 n <= 22, i32 n <= 22, i64 n <= 22, i128 n <= 22,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 22 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>

static int A064899_cmp(const void *x, const void *y)
{
    uint64_t u = *(const uint64_t *)x, v = *(const uint64_t *)y;
    return (u > v) - (u < v);
}

seq_t a(idx_t n)
{
    static bool init = false;
    static uint64_t *prods = NULL;
    static size_t cnt = 0;

    if (!init) {
        init = true;
        const uint32_t LIM = 200000;         /* q limit */
        const uint64_t VMAX = 2ULL * LIM;    /* products <= VMAX are complete */
        bool *comp = (bool *)calloc(LIM + 2, sizeof(bool));
        size_t cap = 4096;
        prods = (uint64_t *)malloc(cap * sizeof(uint64_t));
        if (!comp || !prods) return 0;
        for (uint32_t i = 2; (uint64_t)i * i <= LIM; ++i)
            if (!comp[i])
                for (uint32_t j = i * i; j <= LIM; j += i) comp[j] = true;
        for (uint32_t p = 2; p <= LIM; ++p) {
            if (comp[p]) continue;
            if ((uint64_t)p * (p + 1) > VMAX) break;
            for (uint32_t q = p + 1; q <= LIM; q += p) {   /* q == 1 (mod p) */
                if (comp[q]) continue;
                uint64_t v = (uint64_t)p * q;
                if (v > VMAX) break;
                if (cnt >= cap) {
                    cap *= 2;
                    uint64_t *np = (uint64_t *)realloc(prods, cap * sizeof(uint64_t));
                    if (!np) return 0;
                    prods = np;
                }
                prods[cnt++] = v;
            }
        }
        free(comp);
        qsort(prods, cnt, sizeof(uint64_t), A064899_cmp);
        size_t u = 0;
        for (size_t i = 0; i < cnt; ++i)
            if (i == 0 || prods[i] != prods[i - 1]) prods[u++] = prods[i];
        cnt = u;
    }
    if (n == 0 || n - 1 >= (idx_t)cnt) return 0;
    return (seq_t)prods[(size_t)(n - 1)];
}
