/*
 * A194242  Partial sums of A194241.
 * https://oeis.org/A194242
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{m=1..n} A194241(m), where A194241(m) =
 *            floor(Sum_{k=1..m} frac(k*(1+sqrt(3))/2))
 * Range:     u8 n <= 32, u16 n <= 56, u32 n <= 56, u64 n <= 56, u128 n <= 56,
 *            big any n
 * Validated: partial, pass, 56 terms through n = 56 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static inline int A194242_geq_one(int64_t p, int64_t q)
{
    if (p >= 2)
        return 1;
    int64_t diff = 2 - p;
    unsigned __int128 left = (unsigned __int128)q * (unsigned __int128)q * 3;
    unsigned __int128 right = (unsigned __int128)diff * (unsigned __int128)diff;
    return left >= right;
}

seq_t a(idx_t n)
{
    int64_t p = -1, q = 1;
    int64_t P = 0, Q = 0;
    seq_t cur = 0;
    seq_t total = 0;

    for (idx_t k = 1; k <= n; ++k) {
        P += p;
        Q += q;
        if (A194242_geq_one(P, Q)) {
            ++cur;
            P -= 2;
        }
        total += cur;

        if (k == n)
            break;

        int64_t np = p - 1;
        int64_t nq = q + 1;
        if (A194242_geq_one(np, nq)) {
            p = np - 2;
            q = nq;
        } else {
            p = np;
            q = nq;
        }
    }
    return total;
}
