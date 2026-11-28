/*
 * A298485  Triangle read by rows; row 0 is 1; the n-th row for n>0 contains
 *          the coefficients in the expansion of (2-x)*(1+x)^(n-1).
 * https://oeis.org/A298485
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   a(n) is the coefficient of x^k in the expansion of
 *            (2-x)*(1+x)^(r-1), where r is the unique row with r*(r+1)/2 ≤ n
 *            < (r+1)*(r+2)/2 (i.e. the row that contains the n‑th element
 *            when the triangle is read by rows). Equivalently, T(0,0)=1,
 *            T(1,0)=2, T(1,1)=-1, T(n,k)=T(n-1,k-1)+T(n-1,k)
 * Range:     i8 n <= 57, i16 n <= 196, i32 n <= 644, i64 n <= 2374,
 *            i128 n <= 8061, big any n
 * Validated: full, pass, 9870 terms through n = 9869 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* Find the row containing index n: largest r such that r*(r+1)/2 <= n. */
static idx_t
find_row(idx_t n)
{
    if (n == 0) return 0;
    idx_t lo = 0, hi = 1;
    /* Double hi until its triangular number exceeds n. */
    while (((__int128)hi * (hi + 1)) / 2 <= n)
        hi <<= 1;
    while (lo + 1 < hi) {
        idx_t mid = lo + (hi - lo) / 2;
        if (((__int128)mid * (mid + 1)) / 2 <= n)
            lo = mid;
        else
            hi = mid;
    }
    return lo;
}

/* Compute binomial coefficient C(N,K) for unsigned N,K
   using multiplicative formula with 128‑bit intermediate to avoid overflow. */
#ifdef __cplusplus
typedef seq_t W128;
#else
typedef __int128 W128;
#endif
/* (under big the old __int128 intermediates cut values past 2^127) */
static W128
binom(idx_t N, idx_t K)
{
    if (K > N) return 0;
    if (K > N - K) K = N - K;          /* use symmetry */
    W128 res = 1;
    for (idx_t i = 1; i <= K; ++i) {
        res = res * (W128)(N - i + 1);
        res = res / (W128)i;
    }
    return res;
}

seq_t a(idx_t n)
{
    if (n == 0) return 1;           /* row 0, the single element 1 */

    idx_t r = find_row(n);                              /* row index (>=1) */
    idx_t k = n - (idx_t)(((__int128)r * (r + 1)) / 2); /* column index */

    /* T(r,k) = 2 C(r-1,k) - C(r-1,k-1) = C(r-1,k-1) (2r - 3k) / k, which is 0
       when 2r = 3k even though the binomials themselves overflow at a fixed
       width (the i64 build gave garbage at a(9683) = 0) */
    if (k > 0 && 2 * r == 3 * k) return (seq_t)0;
    W128 bin1 = binom(r - 1, k);                         /* C(r-1,k)   */
    W128 bin2 = (k == 0) ? (W128)0 : binom(r - 1, k - 1); /* C(r-1,k-1) */

    return (seq_t)(bin1 * 2 - bin2);
}
