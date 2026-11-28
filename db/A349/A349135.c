/*
 * A349135  Sum of Kimberling's paraphrase, A003602, and its Dirichlet
 *          inverse.
 * https://oeis.org/A349135
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A003602(n) + A349134(n), where A349134 is the Dirichlet
 *            inverse of A003602: b(1)=1, b(n) = -Sum_{d|n, d>1}
 *            A003602(d)*b(n/d); A003602(n) = (oddpart(n)+1)/2
 * Range:     i8 n <= 200, i16 n <= 16384, i32 n <= 16384, i64 n <= 16384,
 *            i128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t A003602_a(uint64_t n) {
    while ((n & 1) == 0) n >>= 1;
    return (seq_t)((n + 1) >> 1);
}

static int a349135_cmp(const void *x, const void *y) {
    uint64_t p = *(const uint64_t *)x, q = *(const uint64_t *)y;
    return (p > q) - (p < q);
}

seq_t a(idx_t n) {
    uint64_t N = (uint64_t)n;
    /* enumerate divisors */
    size_t cap = 1, cnt = 1;
    uint64_t *divs = (uint64_t *)malloc(sizeof(uint64_t) * 4096);
    cap = 4096;
    divs[0] = 1;
    uint64_t m = N;
    for (uint64_t p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            int e = 0;
            while (m % p == 0) { m /= p; e++; }
            size_t cur = cnt;
            uint64_t pw = 1;
            for (int k = 1; k <= e; k++) {
                pw *= p;
                if (cnt + cur > cap) {
                    cap = (cnt + cur) * 2;
                    divs = (uint64_t *)realloc(divs, sizeof(uint64_t) * cap);
                }
                for (size_t i = 0; i < cur; i++) divs[cnt++] = divs[i] * pw;
            }
        }
    }
    if (m > 1) {
        size_t cur = cnt;
        if (cnt + cur > cap) {
            cap = (cnt + cur) * 2;
            divs = (uint64_t *)realloc(divs, sizeof(uint64_t) * cap);
        }
        for (size_t i = 0; i < cur; i++) divs[cnt++] = divs[i] * m;
    }
    qsort(divs, cnt, sizeof(uint64_t), a349135_cmp);

    seq_t *b = mem_new(seq_t, cnt);
    seq_t *av = mem_new(seq_t, cnt);
    for (size_t i = 0; i < cnt; i++) av[i] = A003602_a(divs[i]);
    b[0] = 1;
    for (size_t i = 1; i < cnt; i++) {
        seq_t s = 0;
        for (size_t j = 0; j < i; j++) {
            if (divs[i] % divs[j] == 0) {
                uint64_t d = divs[i] / divs[j];
                s += A003602_a(d) * b[j];
            }
        }
        b[i] = -s;
    }
    seq_t res = av[cnt - 1] + b[cnt - 1];
    mem_free(b);
    mem_free(av);
    free(divs);
    return res;
}
