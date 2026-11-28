/*
 * A180424  "ARE(n,k)" triangle read by rows. ARE(n,k) is the number of
 *          aperiodic k-reverses of n up to cyclic equivalence.
 * https://oeis.org/A180424
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   ARE(n,k) = Sum_{d|gcd(n,k)} mu(d) * A119963(n/d,k/d), where
 *            A119963(r,k) = binomial(floor(r/2) - (k mod 2)*(1-(r mod 2)),
 *            floor(k/2))
 * Range:     u8 n <= 238, u16 n <= 718, u32 n <= 1275, u64 n <= 1275,
 *            u128 n <= 1275, big any n
 * Validated: full, pass, 1275 terms through n = 1275 (2026-11-26)
 * Helpers:   binomial
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/binomial.h"

static idx_t A180424_gcd(idx_t a, idx_t b)
{
    while (b != 0) {
        idx_t t = a % b;
        a = b;
        b = t;
    }
    return a;
}

/* SHARED_HELPER: Moebius function mu(m) for a native integer */
static int A180424_mu(idx_t m)
{
    int res = 1;
    idx_t p;
    if (m == 1) return 1;
    for (p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            m /= p;
            if (m % p == 0) return 0;
            res = -res;
        }
    }
    if (m > 1) res = -res;
    return res;
}

static seq_t A119963_T(idx_t r, idx_t k)
{
    idx_t sub = (k & 1) * (1 - (r & 1));
    idx_t top = (r >> 1) - sub;
    return binomial(top, k >> 1);
}

seq_t a(idx_t n)
{
    idx_t r = 1;
    idx_t k, g, d;
    seq_t pos = 0, neg = 0;

    while ((r * (r + 1)) / 2 < n) r++;
    k = n - (r * (r - 1)) / 2;

    g = A180424_gcd(r, k);
    for (d = 1; d <= g; d++) {
        int mu;
        seq_t t;
        if (g % d != 0) continue;
        mu = A180424_mu(d);
        if (mu == 0) continue;
        t = A119963_T(r / d, k / d);
        if (mu > 0) pos += t; else neg += t;
    }
    return pos - neg;
}
