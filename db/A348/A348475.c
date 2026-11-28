/*
 * A348475  a(n) = Product_{k=1..A003056(n)} prime(T(n,k)), where T(n,k) =
 *          k-th term in row n of A235791.
 * https://oeis.org/A348475
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = Product_{k=1..A003056(n)} prime(T(n,k)), T(n,k) =
 *            ceil((n+1)/k - (k+1)/2)
 * Range:     u8 n <= 8, u16 n <= 17, u32 n <= 39, u64 n <= 99, u128 n <= 269,
 *            big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <math.h>

seq_t a(idx_t n)
{
    if (n == 0) return 1;
    /* number of columns in row n: largest k with k(k+1)/2 <= n */
    idx_t kmax = 0;
    while ((kmax + 1) * (kmax + 2) / 2 <= n) kmax++;

    /* largest needed prime index is T(n,1) = n */
    double dn = (double)n + 6.0;
    idx_t limit = (idx_t)(dn * (log(dn) + log(log(dn)))) + 20;

    unsigned char *comp = (unsigned char *)calloc((size_t)limit + 1, 1);
    uint32_t *pr = (uint32_t *)malloc(((size_t)n + 2) * sizeof(uint32_t));
    idx_t cnt = 0;
    for (idx_t i = 2; i <= limit && cnt < n; i++) {
        if (!comp[i]) {
            pr[++cnt] = (uint32_t)i;
            for (idx_t j = i * i; j <= limit; j += i) comp[j] = 1;
        }
    }

    seq_t res = 1;
    for (idx_t k = 1; k <= kmax; k++) {
        idx_t num = 2 * (n + 1) - k * (k + 1);
        idx_t den = 2 * k;
        idx_t t = (num + den - 1) / den;
        res = res * (seq_t)pr[t];
    }
    free(comp);
    free(pr);
    return res;
}
