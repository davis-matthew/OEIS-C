/*
 * A356419  Inverse of A067576 considered as a permutation of the positive
 *          integers.
 * https://oeis.org/A356419
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, look, easy
 * Formula:   a(n) = binomial(w(n)+p(n)+1, 2) - p(n), w(n) = A000120(n), p(n)
 *            = A068076(n)
 * Range:     u8 n <= 66, u16 n <= 1412, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   binomial
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/binomial.h"

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    idx_t w = (idx_t)__builtin_popcountll((unsigned long long)n);
    seq_t p = 0;
    idx_t seen = 0;
    for (int pos = 63; pos >= 0; --pos) {
        if ((n >> pos) & 1) {
            idx_t need = w - seen;
            if (need <= (idx_t)pos)
                p += binomial((idx_t)pos, need);
            seen++;
        }
    }
    seq_t s = (seq_t)w + p + 1;
    return s * (s - 1) / 2 - p;
}
