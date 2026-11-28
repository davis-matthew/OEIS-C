/*
 * A177954  Triangle read by rows, A070909 * Pascal's triangle.
 * https://oeis.org/A177954
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Sum_{j=k..n} A070909(n,j)*binomial(j,k); a(m) = T(r,k),
 *            m = r(r+1)/2 + k
 * Range:     u8 n <= 54, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 54 (2026-11-21)
 * Helpers:   isqrt_u64, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"
#include "../utils/isqrt_u64.h"

seq_t a(idx_t n) {
    idx_t r = (isqrt_u64(1 + 8 * n) - 1) / 2;
    while ((r + 1) * (r + 2) / 2 <= n) r++;
    while (r > 0 && r * (r + 1) / 2 > n) r--;
    idx_t k = n - r * (r + 1) / 2;

    size_t R = (size_t)r;
    unsigned char *cur = (unsigned char *)malloc(R + 3);
    unsigned char *nxt = (unsigned char *)malloc(R + 3);
    size_t len = 1, t, j;
    cur[0] = 1;
    for (t = 0; t < R; t++) {
        size_t nl = len + 1;
        for (j = 0; j < nl; j++) {
            int left = (j > 0 && j - 1 < len) ? cur[j - 1] : 0;
            int center = (j < len) ? cur[j] : 0;
            int right = (j + 1 < len) ? cur[j + 1] : 0;
            int pat = (left << 2) | (center << 1) | right;
            nxt[j] = (pat == 4 || pat == 3 || pat == 2) ? 1 : 0;
        }
        unsigned char *tmp = cur; cur = nxt; nxt = tmp;
        len = nl;
    }

    seq_t *p = mem_new(seq_t, R + 2);
    p[0] = 1;
    seq_t result = 0;
    size_t K = (size_t)k;
    for (j = 0; j <= R; j++) {
        /* p holds row j of Pascal's triangle */
        if (j >= K && cur[j]) result += p[K];
        for (size_t i = j + 1; i >= 1; i--)
            p[i] += p[i - 1];
    }
    mem_free(p);
    free(cur);
    free(nxt);
    return result;
}
