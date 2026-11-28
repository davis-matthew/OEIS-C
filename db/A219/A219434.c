/*
 * A219434  a(n) is the maximum number m such that A219365(m) is not divisible
 *          by n.
 * https://oeis.org/A219434
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = max over prime powers p^k || n of a(p^k), where a(p^k) is
 *            the largest m with v_p(A219365(m)) < k. v_p(A219365(m)) =
 *            Sum_{j>=1, p^j<=m} g(floor(m/p^j)), g(q) = q - Sum_{i}
 *            floor(q/A000058(i)) - 1 >= 0, so e(m*p+d) = e(m) + g(m).
 *            Computed by a finite depth-first search over the base-p
 *            digits...
 * Range:     u8 none, u16 none, u32 n <= 3, u64 n <= 6, u128 n <= 16,
 *            big any n
 * Validated: partial, pass, 15 terms through n = 16 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

/* g(q) = q - floor(q/2) - floor(q/3) - floor(q/7) - floor(q/43) - ... - 1, capped at cap */
static unsigned A219434_g(seq_t q, unsigned cap)
{
    seq_t r = q;
    seq_t s = 2;
    while (s <= q) {
        r -= q / s;
        if (s - 1 > q / s) break;      /* next Sylvester number exceeds q */
        s = s * (s - 1) + 1;
    }
    r -= 1;
    if (r >= (seq_t)cap) return cap;
    return (unsigned)(long long)r;
}

static void A219434_dfs(seq_t m, unsigned e, seq_t p, unsigned k, seq_t *best)
{
    if (m > *best) *best = m;
    unsigned g = A219434_g(m, k);
    if (e + g >= k) return;
    unsigned ne = e + g;
    for (seq_t d = 0; d < p; d++) {
        seq_t c = m * p + d;
        if (c <= m || c < d || (c - d) / p != m) continue;   /* overflow guard */
        A219434_dfs(c, ne, p, k, best);
    }
}

static seq_t A219434_primepower(idx_t p, unsigned k)
{
    seq_t best = 0;
    seq_t ps = (seq_t)p;
    for (idx_t m = 1; m < p; m++)
        A219434_dfs((seq_t)m, 0, ps, k, &best);
    return best;
}

seq_t a(idx_t n)
{
    seq_t result = 0;
    idx_t x = n;
    for (idx_t p = 2; p <= x / p; p++) {
        if (x % p) continue;
        unsigned k = 0;
        while (x % p == 0) { x /= p; k++; }
        seq_t v = A219434_primepower(p, k);
        if (v > result) result = v;
    }
    if (x > 1) {
        seq_t v = A219434_primepower(x, 1);
        if (v > result) result = v;
    }
    return result;
}
