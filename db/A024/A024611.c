/*
 * A024611  Position of n^2 - n + 1 in A003136.
 * https://oeis.org/A024611
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = number of Loeschian numbers (A003136, including 0) that
 *            are <= n^2 - n + 1; computed by a sieve (n^2-n+1 =
 *            (n-1)^2+(n-1)*1+1 is always in A003136)
 * Range:     u8 n <= 16, u16 n <= 57, u32 n <= 57, u64 n <= 57, u128 n <= 57,
 *            big any n
 * Validated: partial, pass, 57 terms through n = 57 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>

seq_t a(idx_t n) {
    seq_t mm = (seq_t)n * (seq_t)n - (seq_t)n + 1;
    size_t M = (size_t)(unsigned long long)mm;
    unsigned char *comp = (unsigned char *)calloc(M + 2, 1);
    unsigned char *bad = (unsigned char *)calloc(M + 2, 1);
    size_t p, j, pk;
    for (p = 2; p <= M; p++) {
        if (comp[p]) continue;
        if (p <= M / p) {
            for (j = p * p; j <= M; j += p) comp[j] = 1;
        }
        if (p % 3 == 2) {
            pk = p;
            while (1) {
                for (j = pk; j <= M; j += pk) {
                    if ((j / pk) % p != 0) bad[j] = 1;
                }
                if (pk > M / p / p) break;
                pk *= p * p;
            }
        }
    }
    size_t count = 1; /* zero */
    for (j = 1; j <= M; j++) {
        if (!bad[j]) count++;
    }
    free(comp);
    free(bad);
    return (seq_t)count;
}
