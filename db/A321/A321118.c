/*
 * A321118  T(n,k) = A321119(n) - (-1)^k*A321119(n-2*k)/2 for 0 < k < n, with
 *          T(0,0) = 0 and T(n,0) = T(n,n) = A002530(n+1) for n > 0, triangle
 *          read by rows; unreduced numerator of the weights of
 *          Holladay-Sard's quadrature formula.
 * https://oeis.org/A321118
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy, tabl, frac
 * Formula:   T(n,k) = A321119(n) - (-1)^k*A321119(n-2k)/2 for 0<k<n,
 *            T(n,0)=T(n,n)=A002530(n+1) (n>0), T(0,0)=0; triangle read by
 *            rows, T(n,k)=T(n,n-k)
 * Range:     u8 n <= 36, u16 n <= 136, u32 n <= 561, u64 n <= 2278,
 *            u128 n <= 9045, big any n
 * Validated: full, pass, 11476 terms through n = 11475 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A321118_den(idx_t n)
{
    seq_t v[4];
    v[0] = 4; v[1] = 2; v[2] = 8; v[3] = 10;
    if (n <= 3) return v[n];
    for (idx_t i = 4; i <= n; i++) {
        seq_t c = 4 * v[2] - v[0];
        v[0] = v[1]; v[1] = v[2]; v[2] = v[3]; v[3] = c;
    }
    return v[3];
}

static seq_t A321118_pell(idx_t n)
{
    if (n == 0) return 0;
    if (n <= 2) return 1;
    seq_t p4 = 0, p3 = 1, p2 = 1, p1 = 3;
    for (idx_t i = 4; i <= n; i++) {
        seq_t c = 4 * p2 - p4;
        p4 = p3; p3 = p2; p2 = p1; p1 = c;
    }
    return p1;
}

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n) r++;
    idx_t k = n - r * (r + 1) / 2;
    if (r == 0) return 0;
    if (k == 0 || k == r) return A321118_pell(r + 1);
    if (k > r - k) k = r - k;
    seq_t big = A321118_den(r);
    seq_t small = A321118_den(r - 2 * k) / 2;
    if (k & 1) return big + small;
    return big - small;
}
