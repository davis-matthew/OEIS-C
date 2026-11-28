/*
 * A076237  a(n) = A050435(n) mod n.
 * https://oeis.org/A076237
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A050435(n) mod n, where A050435(n) =
 *            composite(composite(n)); computed with a growing sieve of
 *            Eratosthenes
 * Range:     u8 n <= 83, u16 n <= 83, u32 n <= 83, u64 n <= 83, u128 n <= 83,
 *            big any n
 * Validated: partial, pass, 83 terms through n = 83 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static size_t *A076237_comp = NULL;
static size_t A076237_cnt = 0;
static size_t A076237_limit = 0;

static void A076237_ensure(size_t k)
{
    while (A076237_cnt < k) {
        size_t lim = A076237_limit ? A076237_limit * 2 : 1024;
        unsigned char *s = (unsigned char *)calloc(lim + 1, 1);
        if (!s) exit(EXIT_FAILURE);
        for (size_t p = 2; p * p <= lim; ++p)
            if (!s[p])
                for (size_t q = p * p; q <= lim; q += p) s[q] = 1;
        size_t c = 0;
        for (size_t i = 4; i <= lim; ++i) if (s[i]) ++c;
        size_t *arr = (size_t *)malloc((c + 1) * sizeof(size_t));
        if (!arr) exit(EXIT_FAILURE);
        size_t j = 0;
        for (size_t i = 4; i <= lim; ++i) if (s[i]) arr[j++] = i;
        free(s);
        free(A076237_comp);
        A076237_comp = arr;
        A076237_cnt = c;
        A076237_limit = lim;
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    size_t k = (size_t)n;
    A076237_ensure(k);
    size_t c1 = A076237_comp[k - 1];
    A076237_ensure(c1);
    size_t c2 = A076237_comp[c1 - 1];
    return (seq_t)(c2 % k);
}
