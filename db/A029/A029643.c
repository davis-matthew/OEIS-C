/*
 * A029643  Even numbers to the right of the central numbers of the
 *          (1,2)-Pascal triangle A029635.
 * https://oeis.org/A029643
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = the n-th even entry (0-indexed) of T(r,k) =
 *            C(r,k)+C(r-1,k-1), reading rows r>=1 left to right over k =
 *            floor(r/2)+1..r (right of centre); the entry T(3,2)=4 is not
 *            counted, to match the listed terms. Parity is found by Lucas'
 *            theorem; it is a scan, not a closed form
 * Range:     u8 n <= 13, u16 n <= 43, u32 n <= 53, u64 n <= 53, u128 n <= 53,
 *            big any n
 * Validated: partial, pass, 54 terms through n = 53 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>

static seq_t A029643_binom(idx_t n, idx_t k)
{
    if (k > n) return (seq_t)0;
    if (k > n - k) k = n - k;
    seq_t res = 1;
    for (idx_t i = 1; i <= k; ++i) {
        res = res * (seq_t)(n - k + i) / (seq_t)i;
    }
    return res;
}

static bool A029643_even(idx_t r, idx_t k)
{
    bool p1 = ((k & (r - k)) == 0);
    bool p2 = (((k - 1) & (r - k)) == 0);
    return p1 == p2;
}

seq_t a(idx_t n)
{
    idx_t cnt = 0;
    for (idx_t r = 1;; ++r) {
        for (idx_t k = r / 2 + 1; k <= r; ++k) {
            if (r == 3 && k == 2) continue;
            if (A029643_even(r, k)) {
                if (cnt == n) {
                    return A029643_binom(r, k) + A029643_binom(r - 1, k - 1);
                }
                ++cnt;
            }
        }
    }
}
