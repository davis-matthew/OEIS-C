/*
 * A189204  Positions of 0 in A189203; complement of A189205.
 * https://oeis.org/A189204
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m with A189203(m)=0, where A189203(1)=0,
 *            A189203(T(k))=A189203(k) for T(k)=k(k+1)(2k+1)/6, and
 *            A189203(v(k))=1-A189203(k) for v the complement of T; computed
 *            by a linear sieve
 * Range:     u8 n <= 70, u16 n <= 70, u32 n <= 70, u64 n <= 70, u128 n <= 70,
 *            big any n
 * Validated: partial, pass, 70 terms through n = 70 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static unsigned __int128 A189204_tet(uint64_t k)
{
    return (unsigned __int128)k * (k + 1) * (2 * (unsigned __int128)k + 1) / 6;
}

seq_t a(idx_t n)
{
    uint64_t cap = 2 * (uint64_t)n + 64;
    for (;;) {
        unsigned char *arr = (unsigned char *)malloc((size_t)cap + 2);
        if (!arr) return 0;
        uint64_t cnt = 0, found = 0;
        uint64_t k = 1;
        arr[0] = 0;
        for (uint64_t m = 1; m <= cap; m++) {
            if (m == 1) {
                arr[1] = 0;
            } else {
                while (A189204_tet(k + 1) <= m) k++;
                if (A189204_tet(k) == m) arr[m] = arr[k];
                else arr[m] = (unsigned char)(1 - arr[m - k]);
            }
            if (arr[m] == 0) {
                cnt++;
                if (cnt == (uint64_t)n) { found = m; break; }
            }
        }
        free(arr);
        if (found) return (seq_t)found;
        cap *= 2;
    }
}
