/*
 * A133686  Number of labeled n-node graphs with at most one cycle in each
 *          connected component.
 * https://oeis.org/A133686
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn
 * Formula:   E.g.f. exp(B(x)-1), B = e.g.f. of A129271; a(0) = 1, a(n) =
 *            Sum_{k=1..n} C(n-1,k-1)*A129271(k)*a(n-k)
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 10, u64 n <= 16, u128 n <= 27,
 *            big any n
 * Validated: full, pass, 387 terms through n = 386 (2026-11-26)
 * Helpers:   binomial, ipow, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/ipow.h"
#include "../utils/binomial.h"
#include "../utils/mem.h"

static seq_t A133686_b(idx_t n)
{
    if (n <= 2) return (seq_t)1;
    seq_t trees = ipow((seq_t)n, (seq_t)(n - 2));
    seq_t fact = 1;
    for (idx_t i = 2; i <= n - 3; ++i) fact *= (seq_t)i;
    seq_t sum = 0, term = fact;
    for (idx_t t = 0; t <= n - 3; ++t) {
        sum += term;
        if (t < n - 3) term = (term * (seq_t)n) / (seq_t)(t + 1);
    }
    seq_t mult = ((seq_t)(n - 1) * (seq_t)(n - 2)) / 2;
    return trees + mult * sum;
}

static seq_t *A133686_memo = NULL;
static idx_t A133686_cnt = 0;
static idx_t A133686_cap = 0;

seq_t a(idx_t n)
{
    if (n >= A133686_cap) {
        idx_t nc = n + 64;
        A133686_memo = mem_resize(seq_t, A133686_memo, nc);
        A133686_cap = nc;
    }
    if (A133686_cnt == 0) {
        A133686_memo[0] = 1;
        A133686_cnt = 1;
    }
    while (A133686_cnt <= n) {
        idx_t m = A133686_cnt;
        seq_t s = 0;
        for (idx_t k = 1; k <= m; ++k) {
            s += binomial(m - 1, k - 1) * A133686_b(k) * A133686_memo[m - k];
        }
        A133686_memo[m] = s;
        A133686_cnt++;
    }
    return A133686_memo[n];
}
