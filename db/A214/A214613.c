/*
 * A214613  Abelian complexity function of ordinary paperfolding word
 *          (A014707).
 * https://oeis.org/A214613
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 2, a(4n) = a(2n), a(4n+2) = a(2n+1)+1, a(16n+1) = a(8n+1),
 *            a(16n+{3,7,9,13}) = a(2n+1)+2, a(16n+5) = a(4n+1)+2, a(16n+11) =
 *            a(4n+3)+2, a(16n+15) = a(2n+2)+1 (Madill, Rampersad)
 * Range:     u8 n <= 1024, u16 n <= 1024, u32 n <= 1024, u64 n <= 1024,
 *            u128 n <= 1024, big any n
 * Validated: full, pass, 1024 terms through n = 1024 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* The recurrence of Madill and Rampersad as given in the entry (corrected
   by Kevin Ryde), with n = 16m + r. The old code applied a(2m'+2)+1 to every
   n = 3 (mod 4), which is right only for r = 15 (a(99) = 6, not 8). */
seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n, m;
    if (N <= 1) return (seq_t)2;
    if ((N & 3) == 0) return a((idx_t)(N >> 1));               /* a(4m) = a(2m) */
    if ((N & 3) == 2) return a((idx_t)((N >> 1))) + (seq_t)1;   /* a(4m+2) = a(2m+1)+1 */
    m = N >> 4;
    switch (N & 15) {
    case 1:  return a((idx_t)(8 * m + 1));
    case 3: case 7: case 9: case 13:
             return a((idx_t)(2 * m + 1)) + (seq_t)2;
    case 5:  return a((idx_t)(4 * m + 1)) + (seq_t)2;
    case 11: return a((idx_t)(4 * m + 3)) + (seq_t)2;
    default: return a((idx_t)(2 * m + 2)) + (seq_t)1;           /* 15 */
    }
}
