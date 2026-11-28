/*
 * A045959  Numbers k in A045954 such that k-1 is prime.
 * https://oeis.org/A045959
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th even lucky number k (A045954) such that k-1 is
 *            prime; computed by a lucky-style sieve over even numbers plus a
 *            prime sieve
 * Range:     u8 n <= 26, u16 n <= 1248, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static uint64_t *A045959_terms = NULL;
static size_t A045959_cnt = 0;

static void A045959_build(size_t need)
{
    size_t m = need * 60 + 200;
    while (1) {
        uint64_t *list = (uint64_t *)malloc(m * sizeof(uint64_t));
        for (size_t i = 0; i < m; ++i) list[i] = 2 * (uint64_t)(i + 1);
        size_t len = m;
        size_t i = 1;
        while (i < len) {
            size_t step = (size_t)list[i];
            if (step > len) break;
            size_t write = step - 1;
            for (size_t read = step; read < len; ++read) {
                if ((read + 1) % step != 0) list[write++] = list[read];
            }
            len = write;
            ++i;
        }
        /* prime flags up to 2m */
        size_t lim = 2 * m + 2;
        unsigned char *comp = (unsigned char *)calloc(lim + 1, 1);
        comp[0] = comp[1] = 1;
        for (size_t p = 2; p * p <= lim; ++p) {
            if (!comp[p]) {
                for (size_t q = p * p; q <= lim; q += p) comp[q] = 1;
            }
        }
        uint64_t *res = (uint64_t *)malloc((len + 1) * sizeof(uint64_t));
        size_t rc = 0;
        for (size_t j = 0; j < len; ++j) {
            uint64_t k = list[j];
            if (k >= 2 && !comp[k - 1]) res[rc++] = k;
        }
        free(comp);
        free(list);
        if (rc >= need) {
            free(A045959_terms);
            A045959_terms = res;
            A045959_cnt = rc;
            return;
        }
        free(res);
        m <<= 1;
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if ((size_t)n > A045959_cnt) A045959_build((size_t)n);
    return (seq_t)A045959_terms[(size_t)n - 1];
}
