/*
 * A135184  Triangle read by rows: A000012 * A128229^2 as infinite lower
 *          triangular matrices.
 * https://oeis.org/A135184
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = 1 if k=n; 2n-1 if k=n-1; k^2+3k+1 if k<=n-2 (1<=k<=n);
 *            a(n) = T(r,k) at row r, column k
 * Range:     u8 n <= 78, u16 n <= 78, u32 n <= 78, u64 n <= 78, u128 n <= 78,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 78 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

seq_t a(idx_t n)
{
    idx_t r = 1;
    idx_t rem = n;
    while (rem > r)
    {
        rem -= r;
        r++;
    }
    idx_t k = rem;
    if (k == r)
        return (seq_t)1;
    if (k + 1 == r)
        return (seq_t)2 * (seq_t)r - 1;
    seq_t kk = (seq_t)k;
    return kk * kk + 3 * kk + 1;
}
