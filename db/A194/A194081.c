/*
 * A194081  Smallest m such that A005375(m) = n.
 * https://oeis.org/A194081
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = smallest m with A005375(m) = n, where A005375(0)=0,
 *            A005375(k) = k - A005375(A005375(A005375(A005375(k-1))));
 *            computed by scanning A005375 and recording first occurrences
 * Range:     u8 n <= 185, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

seq_t a(idx_t n) {
    static idx_t *v = NULL;      /* A005375 values */
    static idx_t *first = NULL;  /* first index where A005375 equals value */
    static idx_t cap = 0, len = 0;

    if (v == NULL) {
        cap = 1024;
        v = (idx_t *)malloc(cap * sizeof(idx_t));
        first = (idx_t *)malloc(cap * sizeof(idx_t));
        v[0] = 0;
        first[0] = 0;
        len = 1;
    }

    while (v[len - 1] < n) {
        idx_t i = len;
        if (i >= cap) {
            cap *= 2;
            v = (idx_t *)realloc(v, cap * sizeof(idx_t));
            first = (idx_t *)realloc(first, cap * sizeof(idx_t));
        }
        idx_t x = v[i - 1];
        x = v[x];
        x = v[x];
        x = v[x];
        v[i] = i - x;
        if (v[i] > v[i - 1]) first[v[i]] = i;
        len++;
    }
    return (seq_t)first[n];
}
