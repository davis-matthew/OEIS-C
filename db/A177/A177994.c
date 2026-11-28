/*
 * A177994  Triangle read by rows, A177990 * A070909.
 * https://oeis.org/A177994
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T = A177990 * A070909 as lower triangular matrices; T(n,k) =
 *            Sum_{j=1..n, j odd or j=n} R(j,k) for n>=1, T(0,0)=1, where
 *            R(j,k) is row j of A070909 (Rule 28 CA from a single cell)
 * Range:     u8 n <= 5150, u16 n <= 5150, u32 n <= 5150, u64 n <= 5150,
 *            u128 n <= 5150, big any n
 * Validated: full, pass, 5151 terms through n = 5150 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

seq_t a(idx_t n)
{
    /* find row r and column k of the triangle (row r has r+1 entries) */
    idx_t r = 0;
    idx_t start = 0;
    while (start + r + 1u <= n) {
        start += r + 1u;
        r++;
    }
    idx_t k = n - start;

    if (r == 0) return (seq_t)1;

    size_t len = (size_t)r + 2;
    unsigned char *cur = (unsigned char *)malloc(len);
    unsigned char *nxt = (unsigned char *)malloc(len);
    unsigned long long acc = 0;
    size_t cur_len = 1;
    cur[0] = 1;

    for (idx_t j = 1; j <= r; ++j) {
        size_t nl = cur_len + 1;
        for (size_t i = 0; i < nl; ++i) {
            int left   = (i > 0) ? cur[i - 1] : 0;
            int center = (i < cur_len) ? cur[i] : 0;
            int right  = (i + 1 < cur_len) ? cur[i + 1] : 0;
            int pat = (left << 2) | (center << 1) | right;
            nxt[i] = (pat == 4 || pat == 3 || pat == 2) ? 1 : 0;
        }
        unsigned char *t = cur; cur = nxt; nxt = t;
        cur_len = nl;
        if ((j & 1u) || j == r) {
            if ((size_t)k < cur_len) acc += cur[k];
        }
    }

    free(cur);
    free(nxt);
    return (seq_t)acc;
}
