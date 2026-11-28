/*
 * A108340  A083952 read mod 2.
 * https://oeis.org/A108340
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A083952(n) mod 2. With b(0)=1, S_n = Sum_{i=1..n-1}
 *            b(i)*b(n-i), A083952(n) = 1 if S_n is odd, else 2, and b(n) =
 *            (A083952(n) - S_n)/2
 * Range:     u8 n <= 97, u16 n <= 97, u32 n <= 97, u64 n <= 97, u128 n <= 97,
 *            big any n
 * Validated: partial, pass, 98 terms through n = 97 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

seq_t a(idx_t n) {
    static unsigned char *bits = NULL;
    static int64_t *bc = NULL;
    static size_t cap = 0;
    static size_t len = 0;

    if ((size_t)n >= cap || cap == 0) {
        size_t nc = cap > 0 ? cap : 4;
        while (nc <= (size_t)n) nc <<= 1;
        bits = (unsigned char *)realloc(bits, nc);
        bc = (int64_t *)realloc(bc, nc * sizeof(int64_t));
        cap = nc;
    }
    if (len == 0) {
        bits[0] = 1;
        bc[0] = 1;
        len = 1;
    }
    for (size_t i = len; i <= (size_t)n; ++i) {
        __int128 S = 0;
        for (size_t k = 1; k < i; ++k) {
            S += (__int128)bc[k] * (__int128)bc[i - k];
        }
        int odd = (int)(S & 1);
        int ai = odd ? 1 : 2;
        bits[i] = (unsigned char)odd;
        __int128 diff = (__int128)ai - S;
        bc[i] = (int64_t)(diff / 2);
    }
    if ((size_t)n + 1 > len) len = (size_t)n + 1;
    return (seq_t)bits[n];
}
