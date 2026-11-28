/*
 * A324338  a(n) = A002487(1+A006068(n)).
 * https://oeis.org/A324338
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A002487(1+A006068(n)); A006068(n) = n XOR n/2 XOR n/4
 *            ...; A002487 is Stern's diatomic series, a(0)=0, a(1)=1,
 *            a(2n)=a(n), a(2n+1)=a(n)+a(n+1)
 * Range:     u8 n <= 4782, u16 n <= 16384, u32 n <= 16384, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16385 terms through n = 16384 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static unsigned __int128 A006068_inv(uint64_t n) {
    uint64_t r = n, s = n;
    while (s > 0) {
        s >>= 1;
        r ^= s;
    }
    return (unsigned __int128)r;
}

static seq_t A002487_fusc(unsigned __int128 m) {
    seq_t x = 1, y = 0;
    while (m > 0) {
        if (m & 1) y += x;
        else x += y;
        m >>= 1;
    }
    return y;
}

seq_t a(idx_t n) {
    return A002487_fusc(A006068_inv((uint64_t)n) + 1);
}
