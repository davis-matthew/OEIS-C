/*
 * A253551  Square array: A(row,col) = 2^(row-1) * 1+(2*A156552(col)) =
 *          A156552(A246278(row,col)), read by antidiagonals A(1,1), A(1,2),
 *          A(2,1), A(1,3), A(2,2), A(3,1), ...
 * https://oeis.org/A253551
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   A(row,col) = 2^(row-1) * (2*A005941(col) - 1), read by
 *            antidiagonals
 * Range:     u8 n <= 42, u16 n <= 150, u32 n <= 558, u64 n <= 1275,
 *            u128 n <= 1275, big any n
 * Validated: full, pass, 1275 terms through n = 1275 (2026-11-26)
 * Helpers:   pow2
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/pow2.h"

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;

    /* smallest k with k(k+1)/2 >= n */
    idx_t lo = 1, hi = (idx_t)1 << 33;
    while (lo < hi) {
        idx_t mid = lo + ((hi - lo) >> 1);
        unsigned __int128 t = (unsigned __int128)mid * (mid + 1) / 2;
        if (t >= n) hi = mid; else lo = mid + 1;
    }
    idx_t k = lo;
    idx_t T_prev = (idx_t)((unsigned __int128)(k - 1) * k / 2);
    idx_t offset = n - T_prev - 1;
    idx_t row = offset + 1;
    idx_t col = k - offset;

    /* A156552(col) via prime indices */
    uint32_t *pi = (uint32_t *)malloc((size_t)(col + 1) * sizeof(uint32_t));
    unsigned char *comp = (unsigned char *)calloc((size_t)(col + 1), 1);
    uint32_t c = 0;
    for (idx_t i = 2; i <= col; i++) {
        if (!comp[i]) {
            c++;
            for (idx_t j = i * i; j <= col && i * i <= col; j += i) comp[j] = 1;
        }
        pi[i] = c;
    }

    seq_t s = 0;
    idx_t m = col;
    idx_t j = 0;
    for (idx_t p = 2; p <= m; p++) {
        if (m % p != 0) continue;
        idx_t idx = pi[p];
        while (m % p == 0) {
            m /= p;
            s += pow2(idx - 1 + j);
            j++;
        }
    }
    free(pi);
    free(comp);

    seq_t odd = s * 2 + 1;
    return pow2(row - 1) * odd;
}
