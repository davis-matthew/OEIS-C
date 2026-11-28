/*
 * A065282  Inverse permutation to A065281.
 * https://oeis.org/A065282
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   inverse of A065281. a(1)=1, a(3)=2; for n>=2 with binary length
 *            L: if the top two bits are 10: a(n)=2n+1; if they are 11 and n
 *            is even: a(n)=n-2^(L-2); if they are 11 and n is odd (n>=7):
 *            a(n)=(n-1)/2
 * Range:     u8 n <= 70, u16 n <= 70, u32 n <= 70, u64 n <= 70, u128 n <= 70,
 *            big any n
 * Validated: partial, pass, 70 terms through n = 70 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    if (n == 1) return (seq_t)1;
    if (n == 3) return (seq_t)2;
    unsigned len = 64 - (unsigned)__builtin_clzll((unsigned long long)n);
    unsigned second = (unsigned)((n >> (len - 2)) & 1);
    if (!second) {
        return (seq_t)n * (seq_t)2 + (seq_t)1;
    }
    if (n & 1) {
        return (seq_t)(n >> 1);
    }
    return (seq_t)(n ^ ((idx_t)1 << (len - 2)));
}
