/*
 * A351786  Symmetric array T(n, k), n, k >= 0, read by antidiagonals; for any
 *          m >= 0 with binary expansion Sum_{i >= 0} b_i*2^i, let d(m) =
 *          Sum_{i >= 0} b_i * 2^A130472(i); let t be the inverse of d; T(n,
 *          k) = t(d(n) * d(k)).
 * https://oeis.org/A351786
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base, tabl
 * Formula:   T(n,k) = t(d(n)*d(k)), d(m)=Sum b_i*2^A130472(i); a(n) = T read
 *            by antidiagonals (row n-j... symmetric)
 * Range:     u8 n <= 304, u16 n <= 10010, u32 n <= 10010, u64 n <= 10010,
 *            u128 n <= 10010, big any n
 * Validated: full, pass, 10011 terms through n = 10010 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static long long A130472_e(idx_t i)
{
    if ((i & 1) == 0) return (long long)(i >> 1);
    return -(long long)((i >> 1) + 1);
}

/* d(m) = N * 2^emin, N odd integer (returned), emin via pointer; m > 0 */
static seq_t A351786_dnorm(idx_t m, long long *emin)
{
    long long mn = 0;
    int first = 1;
    idx_t i;
    seq_t N = 0;
    for (i = 0; i < 64; i++) {
        if ((m >> i) & 1) {
            long long e = A130472_e(i);
            if (first || e < mn) { mn = e; first = 0; }
        }
    }
    for (i = 0; i < 64; i++) {
        if ((m >> i) & 1) {
            long long e = A130472_e(i) - mn;
            N += ((seq_t)1) << (int)e;
        }
    }
    *emin = mn;
    return N;
}

seq_t a(idx_t n)
{
    idx_t r = 0;
    {
        /* find r with r(r+1)/2 <= n < (r+1)(r+2)/2 */
        double s = (double)n * 8.0 + 1.0;
        double q = (s > 0) ? (double)(idx_t)0 : 0.0;
        (void)q;
        idx_t lo = 0, hi = 6000000000ULL;
        while (lo < hi) {
            idx_t mid = lo + (hi - lo + 1) / 2;
            if (mid * (mid + 1) / 2 <= n) lo = mid; else hi = mid - 1;
        }
        r = lo;
    }
    idx_t j = n - r * (r + 1) / 2;
    idx_t x = j, y = r - j;
    if (x == 0 || y == 0) return 0;

    long long ex, ey;
    seq_t Nx = A351786_dnorm(x, &ex);
    seq_t Ny = A351786_dnorm(y, &ey);
    long long E = ex + ey;
    seq_t P = Nx * Ny;

    long long nb = 0;
    {
        seq_t t = P;
        while (t > 0) { nb++; t >>= 1; }
    }
    long long absE = E < 0 ? -E : E;
    long long size = 2 * (nb + absE) + 8;
    unsigned char *flags = (unsigned char *)calloc((size_t)size, 1);
    if (!flags) return 0;

    long long maxi = 0;
    {
        seq_t t = P;
        long long p = 0;
        while (t > 0) {
            if ((t & 1) != 0) {
                long long e = p + E;
                long long i = (e >= 0) ? 2 * e : -2 * e - 1;
                flags[i] = 1;
                if (i > maxi) maxi = i;
            }
            t >>= 1;
            p++;
        }
    }
    seq_t res = 0;
    for (long long i = maxi; i >= 0; i--) {
        res = res * 2 + (seq_t)flags[i];
    }
    free(flags);
    return res;
}
