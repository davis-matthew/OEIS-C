/*
 * A025087  s(1)t(n) + s(2)t(n-1) + ... + s(k)t(n-k+1), where k = [ n/2 ], s =
 *          (Fibonacci numbers), t = A014306.
 * https://oeis.org/A025087
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..k} F(i)*t(n-i+1), k = ceil(n/2), F = Fibonacci,
 *            t(j) = A014306(j+1) (0 if j+1 is tetrahedral, else 1)
 * Range:     u8 n <= 22, u16 n <= 44, u32 n <= 51, u64 n <= 51, u128 n <= 51,
 *            big any n
 * Validated: partial, pass, 51 terms through n = 51 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

seq_t a(idx_t n) {
    if (n == 0) return 0;
    idx_t size = n + 2;
    unsigned char *zero = (unsigned char *)calloc((size_t)size, 1);
    if (!zero) return 0;
    for (idx_t m = 1;; m++) {
        unsigned __int128 p = (unsigned __int128)m * (m + 1) * (m + 2) / 6;
        if (p >= (unsigned __int128)size) break;
        zero[(size_t)p] = 1;
    }
    idx_t k = (n + 1) / 2;
    seq_t f0 = 0, f1 = 1; /* F(0), F(1) */
    seq_t sum = 0;
    for (idx_t i = 1; i <= k; i++) {
        idx_t j = n - i + 1;
        if (!zero[(size_t)(j + 1)]) sum += f1;
        seq_t nf = f0 + f1;
        f0 = f1;
        f1 = nf;
    }
    free(zero);
    return sum;
}
