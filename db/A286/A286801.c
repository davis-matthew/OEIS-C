/*
 * A286801  {0->110, 1->010}-transform of the Pell word, A171588.
 * https://oeis.org/A286801
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = {0->110, 1->010}-transform of the Pell word w = A171588;
 *            with k = floor((n-1)/3)+1, r = (n-1) mod 3, w(k) = 1 -
 *            (floor((k+1)/sqrt(2)) - floor(k/sqrt(2))); a(n) = 1 if r=1, or
 *            r=0 and w(k)=0; else 0 (integer square roots only)
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* floor(k/sqrt(2)) = largest s with 2*s*s <= k*k (exact, k >= 1) */
static uint64_t A286801_s(uint64_t k)
{
    unsigned __int128 kk = (unsigned __int128)k * k;
    uint64_t lo = 0, hi = k; /* answer <= k */
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo + 1) / 2;
        unsigned __int128 v = (unsigned __int128)mid * mid * 2;
        if (v <= kk) lo = mid; else hi = mid - 1;
    }
    return lo;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    uint64_t k = (uint64_t)((n - 1) / 3) + 1;
    unsigned r = (unsigned)((n - 1) % 3);
    /* Pell word letter at position k */
    uint64_t d = A286801_s(k + 1) - A286801_s(k);
    unsigned w = (unsigned)(1 - d);
    if (r == 1) return (seq_t)1;
    if (r == 0) return (seq_t)(w == 0 ? 1 : 0);
    return (seq_t)0;
}
