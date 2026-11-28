/*
 * A151795  Let P = g.f. for A151755, then g.f. for present sequence is G =
 *          (P-(x^7+x^15+x^31+x^63+...))/(1+2*x).
 * https://oeis.org/A151795
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   G = (P - (x^7+x^15+x^31+...))/(1+2x), P = g.f. of A151755, so
 *            a(n) = p(n) - [n+1 is a power of 2, n>=7] - 2*a(n-1), a(-1)=0,
 *            where p = A151755: p(n)=0 for n<=4; n=2^i+j: p(n)=2p(j)+p(j+1)
 *            (+1 if j=2^i-1)
 * Range:     u8 n <= 104, u16 n <= 104, u32 n <= 104, u64 n <= 104,
 *            u128 n <= 104, big any n
 * Validated: partial, pass, 105 terms through n = 104 (2026-11-21)
 * Helpers:   ilog2_idx, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include "../utils/ilog2_idx.h"
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    seq_t *p = mem_new(seq_t, (size_t)n + 2);
    for (idx_t k = 0; k <= n; ++k) {
        if (k <= 4) { p[k] = (seq_t)0; continue; }
        idx_t i = ilog2_idx(k);
        idx_t pw = (idx_t)1 << i;
        idx_t j = k - pw;
        seq_t v = p[j];
        v += v;
        v += p[j + 1];
        if (j == pw - 1) v += (seq_t)1;
        p[k] = v;
    }
    seq_t g = (seq_t)0;
    for (idx_t k = 0; k <= n; ++k) {
        seq_t t = p[k];
        t -= g;
        t -= g;
        if (k >= 7 && ((k + 1) & k) == 0) t -= (seq_t)1;
        g = t;
    }
    mem_free(p);
    return g;
}
