/*
 * A182706  Row sums of triangle A182702.
 * https://oeis.org/A182706
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n * A026905(n), where A026905(n) = Sum_{k=1..n} p(k) and
 *            p is the partition number A000041
 * Range:     u8 n <= 6, u16 n <= 20, u32 n <= 74, u64 n <= 289,
 *            u128 n <= 1159, big any n
 * Validated: full, pass, 2000 terms through n = 2000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A182706_p = NULL;    /* p(0..cap-1) */
static seq_t *A182706_s = NULL;    /* partial sums of p(1..i) */
static idx_t A182706_cap = 0;

static void A182706_ensure(idx_t n)
{
    if (n < A182706_cap)
        return;
    idx_t new_cap = n + 1;
    seq_t *np = mem_resize(seq_t, A182706_p, new_cap);
    seq_t *ns = mem_resize(seq_t, A182706_s, new_cap);
    if (!np || !ns)
        abort();
    A182706_p = np;
    A182706_s = ns;
    idx_t start = A182706_cap;
    if (A182706_cap == 0) {
        A182706_p[0] = (seq_t)1;
        A182706_s[0] = (seq_t)0;
        start = 1;
    }
    for (idx_t i = start; i <= n; ++i) {
        seq_t t = (seq_t)0;
        for (idx_t k = 1; ; ++k) {
            idx_t g1 = k * (3 * k - 1) / 2;
            if (g1 > i)
                break;
            if (k & 1)
                t += A182706_p[i - g1];
            else
                t -= A182706_p[i - g1];
            idx_t g2 = k * (3 * k + 1) / 2;
            if (g2 > i)
                continue;
            if (k & 1)
                t += A182706_p[i - g2];
            else
                t -= A182706_p[i - g2];
        }
        A182706_p[i] = t;
        A182706_s[i] = A182706_s[i - 1] + t;
    }
    A182706_cap = new_cap;
}

seq_t a(idx_t n)
{
    if (n < 1)
        return (seq_t)0;
    A182706_ensure(n);
    return (seq_t)n * A182706_s[n];
}
