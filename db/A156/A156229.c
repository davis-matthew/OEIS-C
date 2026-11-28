/*
 * A156229  Partial sums of A052343.
 * https://oeis.org/A156229
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of pairs 0 <= i <= j with T_i + T_j <= n (T_k =
 *            k(k+1)/2), i.e. partial sums of A052343; computed by a
 *            two-pointer scan
 * Range:     u8 n <= 60, u16 n <= 60, u32 n <= 60, u64 n <= 60, u128 n <= 60,
 *            big any n
 * Validated: partial, pass, 61 terms through n = 60 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>

seq_t a(idx_t n)
{
    seq_t N = (seq_t)n;
    seq_t j = 0, tj = 0;
    while (N - tj >= j + 1) {   /* largest j with T_j <= N */
        j++;
        tj += j;
    }
    seq_t i = 0, ti = 0, ans = 0;
    while (ti <= N) {
        while (j > 0 && tj > N - ti) {
            tj -= j;
            j--;
        }
        if (tj > N - ti) break;
        if (j < i) break;
        ans += j - i + 1;
        i++;
        ti += i;
    }
    return ans;
}
