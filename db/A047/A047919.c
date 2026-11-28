/*
 * A047919  Triangular array read by rows: a(n,k) = Sum_{d|k} mu(d)*U(n,k/d)/n
 *          if k|n else 0, where U(n,k) = A047916(n,k) (1<=k<=n).
 * https://oeis.org/A047919
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl, nice, easy
 * Formula:   a(n,k) = Sum_{d|k} mu(d)*U(n,k/d)/n if k|n else 0, where U(n,j)
 *            = phi(n/j)*(n/j)^j*j! if j|n; computed termwise as U(n,j)/n =
 *            phi(m)*m^(j-1)*(j-1)! with m = n/j, flattened by rows
 * Range:     u8 n <= 27, u16 n <= 54, u32 n <= 104, u64 n <= 252,
 *            u128 n <= 665, big any n
 * Validated: full, pass, 7875 terms through n = 7875 (2026-11-26)
 * Helpers:   ipow, mobius_idx, totient_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/ipow.h"
#include "../utils/totient_seq.h"
#include "../utils/mobius_idx.h"

static seq_t A047919_fact(idx_t n)
{
    seq_t r = 1;
    for (idx_t i = 2; i <= n; ++i) r *= (seq_t)i;
    return r;
}

/* U(row,j)/row for j | row */
static seq_t A047919_term(idx_t row, idx_t j)
{
    idx_t m = row / j;
    return totient_seq((seq_t)m) * ipow((seq_t)m, (seq_t)(j - 1)) * A047919_fact(j - 1);
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    idx_t r = 1;
    while (r * (r + 1) / 2 < n) r++;
    idx_t k = n - (r - 1) * r / 2;
    if (r % k != 0) return 0;

    seq_t pos = 0, neg = 0;
    for (idx_t d = 1; d <= k; ++d) {
        if (k % d != 0) continue;
        int mu = mobius_idx(d);
        if (mu == 0) continue;
        seq_t t = A047919_term(r, k / d);
        if (mu > 0) pos += t; else neg += t;
    }
    return pos - neg;
}
