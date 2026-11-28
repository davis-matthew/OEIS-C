/*
 * A130009  Third diagonal of difference array of A130008.
 * https://oeis.org/A130009
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = Sum_{j=0..n} (-1)^(n-j)*binomial(n,j)*c(j), where c =
 *            1,2,1,3,1,5,1,7,... (c(even)=1, c(2k+1)=prime(k+1)); computed as
 *            the n-th forward difference of c at 0 by an in-place difference
 *            table
 * Range:     i8 n <= 6, i16 n <= 8, i32 n <= 8, i64 n <= 8, i128 n <= 8,
 *            big any n
 * Validated: partial, pass, 9 terms through n = 8 (2026-11-21)
 * Helpers:   build_primes, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include "../utils/build_primes.h"
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t need = n / 2 + 1;           /* primes needed (count) */
    idx_t limit = 100;
    uint64_t *pr = NULL;
    size_t cnt = 0;

    for (;;) {
        pr = NULL;
        cnt = 0;
        build_primes(limit, (idx_t **)&pr, &cnt);
        if ((idx_t)cnt >= need)
            break;
        if (pr) free(pr);
        limit *= 2;
    }

    seq_t *c = mem_new(seq_t, (size_t)n + 1);
    for (idx_t j = 0; j <= n; j++) {
        if ((j & 1) == 0)
            c[j] = (seq_t)1;
        else
            c[j] = (seq_t)pr[(size_t)((j - 1) / 2)];
    }
    if (pr) free(pr);

    for (idx_t k = 1; k <= n; k++) {
        for (idx_t j = 0; j + k <= n; j++) {
            c[j] = c[j + 1] - c[j];
        }
    }
    seq_t res = c[0];
    mem_free(c);
    return res;
}
