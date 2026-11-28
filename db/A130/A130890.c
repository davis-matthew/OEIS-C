/*
 * A130890  Number of terms of A061681 having length = n in decimal
 *          representation.
 * https://oeis.org/A130890
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, more
 * Formula:   count terms x of A061681 (x(0)=1, x(k+1)=x(k)+lead(x(k))) with
 *            A055642(x) = n, walking each decade by leading-digit blocks:
 *            within a block where lead = d, the number of terms is
 *            ceil((upper - v)/d). A term exactly equal to 10^k (k >= 1) is
 *            assigned to a(k), matching the OEIS b-file's convention (...
 * Range:     u8 n <= 2, u16 n <= 4, u32 n <= 9, u64 n <= 9, u128 n <= 9,
 *            big any n
 * Validated: partial, pass, 9 terms through n = 9 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

seq_t a(idx_t n)
{
    seq_t v = 1;          /* current term of A061681 */
    seq_t p = 1;          /* 10^(k-1) */
    seq_t cnt = 0;
    int prev_hit = 0;     /* was 10^(k-1) (k>=2) itself a term? */
    int hit = 0;
    for (idx_t k = 1; k <= n; k++) {
        cnt = 0;
        seq_t lim = p * 10;
        while (v < lim) {
            seq_t d = v / p;
            seq_t upper = (d + 1) * p;
            seq_t m = (upper - v + d - 1) / d;
            cnt += m;
            v += m * d;
        }
        hit = (v == lim) ? 1 : 0;
        if (k == n) {
            if (prev_hit) cnt -= 1;
            if (hit) cnt += 1;
            return cnt;
        }
        prev_hit = hit;
        p = lim;
    }
    return cnt;
}
