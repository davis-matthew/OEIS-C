/*
 * A290108  a(n) = A268819(n) mod 8.
 * https://oeis.org/A290108
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A268819(n) mod 8, where A268819(n) = F(n,65537), F(p,q)=0
 *            for p<=1; F(2p,q)=F(p,q) XOR (q XOR (q>>1)); F(2p+1,q)=F(q mod
 *            (2p+1), 2p+1) XOR ((2p+1) AND q)
 * Range:     u8 n <= 65536, u16 n <= 65536, u32 n <= 65536, u64 n <= 65536,
 *            u128 n <= 65536, big any n
 * Validated: full, pass, 65536 terms through n = 65536 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A268819_val(uint64_t p)
{
    uint64_t q = 65537ULL;
    uint64_t acc = 0;
    while (p > 1) {
        if (p & 1ULL) {
            acc ^= (p & q);
            uint64_t r = q % p;
            q = p;
            p = r;
        } else {
            acc ^= (q ^ (q >> 1));
            p >>= 1;
        }
    }
    return acc;
}

seq_t a(idx_t n)
{
    return (seq_t)(A268819_val((uint64_t)n) % 8ULL);
}
