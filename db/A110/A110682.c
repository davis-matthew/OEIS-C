/*
 * A110682  A convolution triangle of numbers based on A027307.
 * https://oeis.org/A110682
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(0,0)=1; T(m,k) = Sum_{j>=0} T(m-1,k-1+j)*A006318(j), 0<=k<=m;
 *            a(n) = T(r,k) with n = r(r+1)/2 + k, 0<=k<=r. Schroeder numbers:
 *            S(0)=1, S(m) = S(m-1) + Sum_{i=0}^{m-1} S(i)*S(m-1-i)
 * Range:     u8 n <= 9, u16 n <= 27, u32 n <= 77, u64 n <= 230, u128 n <= 819,
 *            big any n
 * Validated: full, pass, 4950 terms through n = 4949 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n) r++;
    idx_t k0 = n - r * (r + 1) / 2;

    size_t sz = (size_t)r + 2;
    seq_t *S = mem_new(seq_t, sz);
    seq_t *prev = mem_new(seq_t, sz);
    seq_t *cur = mem_new(seq_t, sz);

    S[0] = 1;
    for (size_t m = 1; m <= (size_t)r; m++) {
        seq_t s = S[m - 1];
        for (size_t i = 0; i < m; i++) s += S[i] * S[m - 1 - i];
        S[m] = s;
    }

    prev[0] = 1;
    for (size_t m = 1; m <= (size_t)r; m++) {
        for (size_t k = 0; k <= m; k++) {
            seq_t sum = 0;
            size_t i0 = (k >= 1) ? k - 1 : 0;
            for (size_t i = i0; i < m; i++) {
                sum += prev[i] * S[i + 1 - k];
            }
            cur[k] = sum;
        }
        for (size_t k = 0; k <= m; k++) prev[k] = cur[k];
    }

    seq_t res = prev[(size_t)k0];
    mem_free(S);
    mem_free(prev);
    mem_free(cur);
    return res;
}
