/*
 * A268816  Row 6 of A269158.
 * https://oeis.org/A268816
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A269158(6,n) = F(6,2n-1), with F(0,q)=F(1,q)=0,
 *            F(2p,q)=F(p,q) XOR A003188(q), F(2p+1,q)=F(q mod (2p+1), 2p+1)
 *            XOR ((2p+1) AND q)
 * Range:     u8 n <= 128, u16 n <= 16384, u32 n <= 16384, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t q = (seq_t)2 * (seq_t)n - 1;
    seq_t gray = q ^ (q >> 1);
    /* F(3,q) = F(q mod 3, 3) XOR (3 & q); F(2,3) = Gray(3) = 2, F(0,3)=F(1,3)=0 */
    int r = (int)(q % 3);
    seq_t f3 = (seq_t)(r == 2 ? 2 : 0) ^ (q & 3);
    /* F(6,q) = F(3,q) XOR Gray(q) */
    return f3 ^ gray;
}
