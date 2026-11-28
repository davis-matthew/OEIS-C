/*
 * A194200  [sum{(k*e) : 1<=k<=n}], where [ ]=floor, ( )=fractional part.
 * https://oeis.org/A194200
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   with B(x) = floor(x (e-2)) and T = n(n+1)/2, sum_{k<=n} frac(k e)
 *            = e T - 2T - sum B(k), so a(n) = B(T) - sum_{k=1..n} B(k); each B
 *            exact from a convergent of e - 2 (T < 2^64)
 * Range:     u8 n <= 513, u16 n <= 5000, u32 n <= 5000, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 5000 terms through n = 5000 (2026-11-22)
 * Helpers:   beatty_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/beatty_u64.h"

/* running sum of B(k), so consecutive calls cost O(1) each */
static uint64_t A194200_k = 0;
static unsigned __int128 A194200_s = 0;

seq_t a(idx_t n)
{
    uint64_t T = (uint64_t)n * ((uint64_t)n + 1) / 2, m;
    if ((uint64_t)n < A194200_k) { A194200_k = 0; A194200_s = 0; }
    while (A194200_k < (uint64_t)n) {
        m = ++A194200_k;
        A194200_s += beatty_u64(m, 1516595832860057669ULL, 2111421691000680031ULL, 1);
    }
    m = T;
    return (seq_t)(uint64_t)((unsigned __int128)beatty_u64(m, 1516595832860057669ULL, 2111421691000680031ULL, 1) - A194200_s);
}
