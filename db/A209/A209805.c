/*
 * A209805  Triangle read by rows: T(n,k) is the number of k-block noncrossing
 *          partitions of n-set up to rotations.
 * https://oeis.org/A209805
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = (1/n)*((Sum_{d|gcd(n,k)} phi(d)*A103371(n/d-1,k/d-1)) *
 *            + (Sum_{d|gcd(n,k-1)} phi(d)*A103371(n/d-1,(n+1-k)/d-1)) -
 *            A132812(n,k)), * with A103371(m,j) = C(m,j)*C(m+1,j+1),
 *            A132812(n,k) = C(n,k)*C(n,k-1) = n*A001263(n,k). * The d=1 terms
 *            combine to C(n-1,k-1)*C(n+1,k) - n*N(n,k), so * T(n,...
 * Range:     u8 n <= 48, u16 n <= 110, u32 n <= 285, u64 n <= 838,
 *            u128 n <= 1275, big any n
 * Validated: full, pass, 1275 terms through n = 1275 (2026-11-26)
 * Helpers:   binomial, gcd
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/binomial.h"
#include "../utils/gcd.h"

static idx_t T209805_gcd(idx_t a, idx_t b)
{
    while (b) { idx_t t = a % b; a = b; b = t; }
    return a;
}

static idx_t T209805_phi(idx_t m)
{
    idx_t r = m, p;
    for (p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            while (m % p == 0) m /= p;
            r -= r / p;
        }
    }
    if (m > 1) r -= r / m;
    return r;
}

static seq_t T209805_A103371(idx_t m, idx_t j)
{
    return binomial(m, j) * binomial(m + 1, j + 1);
}

/* Narayana N(n,k) = C(n-1,k-1)*C(n,k-1)/k, exact division */
static seq_t T209805_narayana(idx_t n, idx_t k)
{
    seq_t b1 = binomial(n - 1, k - 1);
    seq_t b2 = binomial(n, k - 1);
    seq_t kk = (seq_t)k;
    seq_t g = gcd(b1, kk);
    b1 = b1 / g;
    kk = kk / g;
    b2 = b2 / kk;
    return b1 * b2;
}

seq_t a(idx_t idx)
{
    idx_t n = 1, k, g, d;
    seq_t rest = 0, x, y, qy, ry, xr, sn, total;
    while (n * (n + 1) / 2 < idx) n++;
    k = idx - n * (n - 1) / 2;

    /* d >= 2 terms (small) */
    g = T209805_gcd(n, k);
    for (d = 2; d <= g; d++)
        if (g % d == 0)
            rest += (seq_t)T209805_phi(d) * T209805_A103371(n / d - 1, k / d - 1);
    g = T209805_gcd(n, k - 1);
    for (d = 2; d <= g; d++)
        if (g % d == 0)
            rest += (seq_t)T209805_phi(d) * T209805_A103371(n / d - 1, (n + 1 - k) / d - 1);

    /* d = 1 combined: x*y with x = C(n-1,k-1), y = C(n+1,k) */
    sn = (seq_t)n;
    x = binomial(n - 1, k - 1);
    y = binomial(n + 1, k);
    qy = y / sn;
    ry = y % sn;
    xr = x * ry;                       /* < x*n, small */
    total = x * qy + xr / sn + (xr % sn + rest) / sn;
    return total - T209805_narayana(n, k);
}
