/*
 * A047766  Number of dissectable polyhedra with n tetrahedral cells with
 *          symmetry of type N or chiral pairs with symmetry of type O.
 * https://oeis.org/A047766
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (A001764(m) - A047764(n))/2 if n=6m+2, else 0;
 *            equivalently with g(k)=binomial(3k,k)/(2k+1) = A001764(k):
 *            a(6m+2) = (g(m) - [m even]*g(m/2) - [m
 *            odd]*[x^((m-1)/2)]G(x)^2)/2, where [x^j]G^2 =
 *            2*binomial(3j+2,j)/(3j+2)
 * Range:     u8 n <= 25, u16 n <= 43, u32 n <= 73, u64 n <= 78, u128 n <= 78,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 78 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t a047766_binom(idx_t n, idx_t k)
{
    if (k > n) return 0;
    if (k > n - k) k = n - k;
    seq_t r = 1;
    for (idx_t i = 1; i <= k; ++i) {
        r = r * (seq_t)(n - k + i) / (seq_t)i;
    }
    return r;
}

static seq_t a047766_g(idx_t k)
{
    return a047766_binom(3 * k, k) / (seq_t)(2 * k + 1);
}

seq_t a(idx_t n)
{
    if (n < 2 || n % 6 != 2) return 0;
    idx_t m = (n - 2) / 6;
    seq_t t = a047766_g(m);
    seq_t s;
    if (m % 2 == 0) {
        s = a047766_g(m / 2);
    } else {
        idx_t j = (m - 1) / 2;
        s = (seq_t)2 * a047766_binom(3 * j + 2, j) / (seq_t)(3 * j + 2);
    }
    return (t - s) / 2;
}
