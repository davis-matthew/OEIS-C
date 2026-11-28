/*
 * A186519  Row sums of A186518.
 * https://oeis.org/A186519
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} T(n,k) where T(n,k) = [x^(n-k)]
 *            Product_{j=1..k-1} (1+x+...+x^(j-1)) mod 2 (A186518 row n);
 *            computed by polynomial multiplication mod 2
 * Range:     u8 n <= 134, u16 n <= 134, u32 n <= 134, u64 n <= 134,
 *            u128 n <= 134, big any n
 * Validated: partial, pass, 134 terms through n = 134 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

seq_t a(idx_t n) {
    if (n == 0) return 0;
    size_t D = (size_t)n;               /* degrees 0..n-1 needed */
    unsigned char *P = (unsigned char *)calloc(D + 1, 1);
    unsigned char *S = (unsigned char *)calloc(D + 1, 1);
    size_t cnt = 0;
    P[0] = 1;
    for (size_t k = 1; k <= (size_t)n; k++) {
        cnt += P[(size_t)n - k];
        if (k == (size_t)n) break;
        /* P *= (1 + x + ... + x^(k-1)) mod 2, truncated to degree n-1 */
        unsigned char run = 0;
        for (size_t d = 0; d < (size_t)n; d++) {
            run ^= P[d];
            S[d] = run;
        }
        for (size_t d = 0; d < (size_t)n; d++) {
            unsigned char v = S[d];
            if (d >= k) v ^= S[d - k];
            P[d] = v;
        }
    }
    free(P);
    free(S);
    return (seq_t)cnt;
}
