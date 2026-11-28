/*
 * A023614  Convolution of Fibonacci numbers and A014306.
 * https://oeis.org/A023614
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{j=0..n} Fibonacci(j+1)*A014306(n-j+1) =
 *            Fibonacci(n+3) - 1 - Sum_{m>=1, T=m(m+1)(m+2)/6 <= n+1}
 *            Fibonacci(n+2-T)
 * Range:     u8 n <= 11, u16 n <= 23, u32 n <= 33, u64 n <= 33, u128 n <= 33,
 *            big any n
 * Validated: partial, pass, 34 terms through n = 33 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    idx_t len = n + 4;
    seq_t *F = mem_new(seq_t, (size_t)len);
    F[0] = 0;
    F[1] = 1;
    for (idx_t i = 2; i < len; i++) F[i] = F[i - 1] + F[i - 2];
    seq_t r = F[n + 3] - 1;
    for (idx_t m = 1;; m++) {
        unsigned __int128 T = (unsigned __int128)m * (m + 1) * (m + 2) / 6;
        if (T > (unsigned __int128)n + 1) break;
        r -= F[n + 2 - (idx_t)T];
    }
    mem_free(F);
    return r;
}
