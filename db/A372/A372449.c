/*
 * A372449  a(n) = A000523(A372444(n)); One less than the length of binary
 *          expansion of the n-th iterate of 27 with A371094.
 * https://oeis.org/A372449
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = floor(log2(A372444(n))), A372444(0)=27, A372444(n+1) =
 *            A371094(A372444(n)). With M = 3x+1 = 2^e*o (o odd): next M =
 *            2^e*(3M+2^e), so e' = 2e + v2(3o+1) and o' = odd part of 3o+1 (a
 *            reduced Collatz step on o). Then x = (M-1)/3, and floor(log2 x)
 *            is read off from e and the leading bits of o
 * Range:     u8 n <= 6, u16 n <= 14, u32 n <= 30, u64 n <= 62, u128 n <= 126,
 *            big any n
 * Validated: full, pass, 1002 terms through n = 1001 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t e = 1;          /* v2(3*27+1) = v2(82) */
    uint64_t o = 41;      /* odd part of 82 */
    for (idx_t i = 0; i < n; i++) {
        uint64_t t = 3 * o + 1;
        int v = 0;
        while ((t & 1) == 0) {
            t >>= 1;
            v++;
        }
        e = e * 2 + (seq_t)v;
        o = t;
    }
    int b = 0;
    uint64_t t = o;
    while (t) {
        b++;
        t >>= 1;
    }
    if (b == 1) return e - 2;
    seq_t L = e + (seq_t)b;
    uint64_t thr = ((uint64_t)3) << (b - 2);
    if (o > thr) return L - 2;
    return L - 3;
}
