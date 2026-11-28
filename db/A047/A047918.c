/*
 * A047918  Triangular array read by rows: a(n,k) = Sum_{d|k} mu(d)*U(n,k/d)
 *          if k|n else 0, where U(n,k) = A047916(n,k) (1<=k<=n).
 * https://oeis.org/A047918
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl, nice, easy
 * Formula:   a(n,k) = Sum_{d|k} mu(d)*U(n,k/d) if k|n else 0, U(n,j) =
 *            phi(n/j)*(n/j)^j*j! if j|n else 0; sequence is the triangle read
 *            by rows
 * Range:     u8 n <= 20, u16 n <= 44, u32 n <= 90, u64 n <= 230,
 *            u128 n <= 629, big any n
 * Validated: full, pass, 7875 terms through n = 7875 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static int A047918_mu(idx_t m)
{
    int s = 1;
    for (idx_t p = 2; p * p <= m; ++p) {
        if (m % p == 0) {
            m /= p;
            if (m % p == 0) return 0;
            s = -s;
        }
    }
    if (m > 1) s = -s;
    return s;
}

static idx_t A047918_phi(idx_t m)
{
    idx_t r = m;
    for (idx_t p = 2; p * p <= m; ++p) {
        if (m % p == 0) {
            while (m % p == 0) m /= p;
            r -= r / p;
        }
    }
    if (m > 1) r -= r / m;
    return r;
}

/* U(n,j) with j | n: phi(m)*m^j*j!, m = n/j */
static seq_t A047918_U(idx_t n, idx_t j)
{
    idx_t m = n / j;
    seq_t v = (seq_t)A047918_phi(m);
    for (idx_t i = 0; i < j; ++i) v *= (seq_t)m;
    for (idx_t i = 2; i <= j; ++i) v *= (seq_t)i;
    return v;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    idx_t r = 1, rem = n;
    while (rem > r) { rem -= r; ++r; }
    idx_t k = rem;
    if (r % k != 0) return 0;

    seq_t pos = 0, neg = 0;
    for (idx_t d = 1; d <= k; ++d) {
        if (k % d != 0) continue;
        int mu = A047918_mu(d);
        if (mu == 0) continue;
        seq_t u = A047918_U(r, k / d);
        if (mu > 0) pos += u; else neg += u;
    }
    return pos - neg;
}
