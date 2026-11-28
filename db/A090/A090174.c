/*
 * A090174  Triangle read by rows, related to Pascal's triangle read mod 2.
 * https://oeis.org/A090174
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy, tabl
 * Formula:   a(n,k) = A091533(n,k) mod 2, where T(0,0)=T(1,0)=T(1,1)=1 and
 *            T(n,k) = T(n-1,k)+T(n-1,k-1)+T(n-2,k)+T(n-2,k-1)+T(n-2,k-2);
 *            computed mod 2 row by row, and a(n) is read from row r at column
 *            k = n - r(r+1)/2
 * Range:     u8 n <= 104, u16 n <= 104, u32 n <= 104, u64 n <= 104,
 *            u128 n <= 104, big any n
 * Validated: partial, pass, 105 terms through n = 104 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n) ++r;
    idx_t col = n - r * (r + 1) / 2;

    size_t sz = (size_t)r + 4;
    /* arrays indexed with offset 2 so that k-1, k-2 are valid */
    unsigned char *p2 = (unsigned char *)calloc(sz, 1);
    unsigned char *p1 = (unsigned char *)calloc(sz, 1);
    unsigned char *cur = (unsigned char *)calloc(sz, 1);
    if (!p2 || !p1 || !cur) abort();

    /* row 0 in p2, row 1 in p1 */
    p2[2] = 1;
    p1[2] = 1;
    p1[3] = 1;
    unsigned char result;

    if (r == 0) {
        result = p2[2 + col];
    } else if (r == 1) {
        result = p1[2 + col];
    } else {
        for (idx_t i = 2; i <= r; ++i) {
            for (size_t j = 0; j < sz; ++j) cur[j] = 0;
            for (idx_t k = 0; k <= i; ++k) {
                size_t x = (size_t)k + 2;
                unsigned v = p1[x] + p1[x - 1] + p2[x] + p2[x - 1] + p2[x - 2];
                cur[x] = (unsigned char)(v & 1u);
            }
            unsigned char *t = p2;
            p2 = p1;
            p1 = cur;
            cur = t;
        }
        result = p1[2 + col];
    }

    free(p2);
    free(p1);
    free(cur);
    return (seq_t)result;
}
