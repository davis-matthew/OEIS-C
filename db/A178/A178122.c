/*
 * A178122  Triangle T(n,m) = A060187(n+1,m+1) + 2*binomial(n,m) - 2, read by
 *          rows.
 * https://oeis.org/A178122
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl, easy
 * Formula:   T(n,m) = A060187(n+1,m+1) + 2*binomial(n,m) - 2, read by rows;
 *            a(n) = T(r,m) with r*(r+1)/2 <= n < (r+1)*(r+2)/2, m = n -
 *            r*(r+1)/2. A060187(i,1)=A060187(i,i)=1,
 *            A060187(i,k)=(2i-2k+1)*A060187(i-1,k-1)+(2k-1)*A060187(i-1,k)
 * Range:     u8 n <= 16, u16 n <= 30, u32 n <= 69, u64 n <= 176,
 *            u128 n <= 446, big any n
 * Validated: full, pass, 1326 terms through n = 1325 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n)
        r++;
    idx_t m = n - r * (r + 1) / 2;

    /* Eulerian numbers of type B, row i = r+1, column k = m+1 */
    idx_t rows = r + 1;
    seq_t *e = mem_new(seq_t, rows + 2);
    e[1] = 1;
    for (idx_t i = 2; i <= rows; i++) {
        e[i] = 1;
        for (idx_t j = i - 1; j >= 2; j--) {
            e[j] = (seq_t)(2 * i - 2 * j + 1) * e[j - 1]
                 + (seq_t)(2 * j - 1) * e[j];
        }
        e[1] = 1;
    }
    seq_t eul = e[m + 1];
    mem_free(e);

    /* Pascal row r */
    seq_t *p = mem_new(seq_t, r + 2);
    p[0] = 1;
    for (idx_t i = 1; i <= r; i++) {
        for (idx_t j = i; j >= 1; j--)
            p[j] += p[j - 1];
    }
    seq_t bin = p[m];
    mem_free(p);

    return eul + (seq_t)2 * bin - 2;
}
