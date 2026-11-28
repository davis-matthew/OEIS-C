/*
 * A121281  Triangle T(n,k) read by rows: T(n,0) = A002110(n) and T(n,k) =
 *          A002110(n)/prime(k) for 1<=k<=n.
 * https://oeis.org/A121281
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,0) = prime(1)...prime(n); T(n,k) = the same product without prime(k)
 * Range:     u8 n <= 14, u16 n <= 27, u32 n <= 54, u64 n <= 135,
 *            u128 n <= 377, big any n
 * Validated: full, pass, 7260 terms through n = 7259 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* products only: exact mod 2^w in fixed widths */
seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, n = 0;
    while ((n + 1) * (n + 2) / 2 <= N) n++;
    uint64_t k = N - n * (n + 1) / 2;
    seq_t v = 1;
    uint64_t c = 0;
    for (uint64_t p = 2; c < n; p++) {
        int pr = 1;
        for (uint64_t q = 2; q * q <= p; q++) if (p % q == 0) { pr = 0; break; }
        if (!pr) continue;
        c++;
        if (c != k) v *= (seq_t)p;
    }
    return v;
}
