/*
 * A188014  a(n) = [nr]-[nr-kr]-[kr], where r=(1+sqrt(5))/2, k=4, [ ]=floor.
 * https://oeis.org/A188014
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = [n r] - [n r - 4 r] - [4 r], where r = (1+sqrt(5))/2;
 *            [m r] = m + [m (r-1)] for m >= 0 and -[|m| r] - 1 for m < 0,
 *            with [m (r-1)] taken exactly from a convergent of r-1 with
 *            denominator near 2^64
 * Range:     u8 n <= 1000, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-22)
 * Helpers:   beatty_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/beatty_u64.h"

/* floor(m*(r-1)), r the golden ratio: r-1 ~ 7540113804746346429 / 12200160415121876738 (it is larger) */
static uint64_t frac_phi(uint64_t m)
{
    return beatty_u64(m, 7540113804746346429ULL, 12200160415121876738ULL, 1);
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    /* [4 r] = 6 */
    if (m >= 4)   /* [n r] - [(n-4) r] = 4 + frac_phi(n) - frac_phi(n-4) */
        return (seq_t)(frac_phi(m) + 4 - frac_phi(m - 4) - 6);
    /* n < 4: [(n-4) r] = -[(4-n) r] - 1, all terms small */
    {
        int64_t fn = (int64_t)(m + frac_phi(m));
        int64_t j = (int64_t)(4 - m);
        int64_t fj = j + (int64_t)frac_phi((uint64_t)j);
        return (seq_t)(fn + fj + 1 - 6);
    }
}
