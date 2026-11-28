/*
 * A342818  Length of the longest monochromatic arithmetic progressions of
 *          difference d in the Thue-Morse sequence (A010060).
 * https://oeis.org/A342818
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(2d) = a(d) (t(2x) = t(x), t(2x+1) = 1 - t(x)); for odd d an
 *            exhaustive search over starts below 6*2^M, M grown until the
 *            longest run spans less than 2^M, which provably finds the
 *            maximum (see the comment in the code)
 * Range:     u8 n <= 254, u16 n <= 2048, u32 n <= 2048, u64 n <= 2048,
 *            u128 n <= 2048, big any n
 * Validated: full, pass, 2048 terms through n = 2048 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* Thue-Morse t(x) = parity of the binary weight of x. Since t(2x) = t(x) and
   t(2x+1) = 1 - t(x), an AP of difference 2d is monochromatic iff the AP of
   difference d through the halved positions is: a(2d) = a(d), so d is odd.

   Exhaustive and exact for odd d: take 2^M > (P-1) d with P = number of
   terms that span less than 2^M. A start s = s0 + 2^M u (s0 < 2^M) puts the
   first P terms below (u+2) 2^M, so their colours are t(low part) xor t(u)
   or xor t(u+1); u = 0..5 realise all four pairs (t(u), t(u+1)), so some
   start below 6*2^M has the same first P colours. Hence the longest run over
   starts below 6*2^M is at least min(L, P), L the true maximum; if it is
   less than P it is L, otherwise M grows. (The old search cut off at 2^22
   and missed, e.g., a(1023) = 1028.) */
static uint64_t A342818_odd(uint64_t d)
{
    unsigned M = 1;
    while (((uint64_t)1 << M) <= 4 * d) M++;
    for (;;) {
        uint64_t W = (uint64_t)1 << M, P = (W - 1) / d + 1, best = 0, s;
        for (s = 0; s < 6 * W; s++) {
            int b = __builtin_parityll(s);
            uint64_t len = 1, pos = s + d;
            while (__builtin_parityll(pos) == b) { len++; pos += d; }
            if (len > best) best = len;
        }
        if (best < P) return best;
        M++;
    }
}

seq_t a(idx_t n)
{
    uint64_t d = (uint64_t)n;
    if (d == 0) return 0;
    while ((d & 1) == 0) d >>= 1;
    return (seq_t)A342818_odd(d);
}
