/*
 * A101409  Triangle read by rows: T(n,k) is the number of noncrossing trees
 *          with n edges in which the leftmost leaf is at level k.
 * https://oeis.org/A101409
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = T(r,c) where r = ceil((sqrt(8*n+1)-1)/2), c = n -
 *            r*(r-1)/2, and T(r,c) = Σ_{i=0}^{c-1} ((c+i)/(2*r-c+i)) *
 *            binom(c-1,i) * binom(3*r-2*c+i-1, r-c)
 * Range:     u8 n <= 15, u16 n <= 45, u32 n <= 120, u64 n <= 378,
 *            u128 n <= 1081, big any n
 * Validated: full, pass, 1275 terms through n = 1275 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <sys/types.h>

#ifdef __cplusplus
typedef seq_t W128;
#else
typedef unsigned __int128 W128;
#endif

/* binomial in W128: the products below pass 2^64 while the term still fits
   (the u64 build was wrong from a(326)), and pass 2^128 under big */
static W128 A101409_binom(idx_t n, idx_t k)
{
    W128 r = 1;
    idx_t i;
    if (k > n) return 0;
    if (k > n - k) k = n - k;
    for (i = 1; i <= k; ++i) { r *= (W128)(n - k + i); r /= (W128)i; }
    return r;
}

static seq_t triangle_term(idx_t row, idx_t col)
{
    W128 sum = 0;
    idx_t nmk = row - col;               /* n - k  */
    for (idx_t i = 0; i < col; ++i) {
        W128 bin1 = A101409_binom(col - 1, i);
        idx_t arg2 = 3 * row - 2 * col + i - 1;
        W128 bin2 = A101409_binom(arg2, nmk);
        W128 prod = (W128)(col + i) * bin1 * bin2;
        sum += prod / (W128)(2 * row - col + i);
    }
    return (seq_t)sum;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;              /* offset is 1, so n≥1 in practice */
    /* find row r so that r*(r+1)/2 ≥ n */
    idx_t r = 1;
    while (r * (r + 1) / 2 < n) ++r;
    idx_t prev = r * (r - 1) / 2;
    idx_t c = n - prev;                 /* column index */
    return triangle_term(r, c);
}
