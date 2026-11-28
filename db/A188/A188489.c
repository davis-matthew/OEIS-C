/*
 * A188489  Exponential transform of (A000275 number of pairs of permutations
 *          with rise/rise forbidden).
 * https://oeis.org/A188489
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (1/n) * Sum_{k=1..n} A000275(k)*a(n-k), a(0) = 1, with
 *            A000275(n) = Sum_{r=0..n-1} (-1)^(r+n+1) binomial(n,r)^2
 *            A000275(r), A000275(0) = 1. The division by n is carried out
 *            term by term (quotient/remainder), so no intermediate value
 *            exceeds roughly a(n)
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 9, u64 n <= 14, u128 n <= 22,
 *            big any n
 * Validated: full, pass, 251 terms through n = 250 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

#define A188489_MAX 1024

static seq_t *A188489_b = 0;   /* A000275 */
static seq_t *A188489_f = 0;   /* A188489 */
static idx_t A188489_cnt = 0;

seq_t a(idx_t n)
{
    idx_t m, r, k;
    if (n >= A188489_MAX)
        n = A188489_MAX - 1;
    if (A188489_b == 0) {
        A188489_b = mem_new(seq_t, A188489_MAX);
        A188489_f = mem_new(seq_t, A188489_MAX);
        A188489_b[0] = 1;
        A188489_f[0] = 1;
        A188489_cnt = 1;
    }
    for (m = A188489_cnt; m <= n; m++) {
        seq_t mm = (seq_t)m;
        seq_t Qp = 0, Qn = 0, Rp = 0, Rn = 0, c = 1;
        seq_t Q, rr, S, Sq, Sr;
        /* b(m)/m = Sum +- c^2 b(r) / m, with c = binomial(m, r) */
        for (r = 0; r < m; r++) {
            seq_t y = c * A188489_b[r];
            seq_t yq = y / mm, yr = y % mm;
            seq_t tq = c * yq, tr = c * yr;
            tq += tr / mm;
            tr %= mm;
            if (((r + m + 1) & 1) == 0) {
                Qp += tq;
                Rp += tr;
            } else {
                Qn += tq;
                Rn += tr;
            }
            c = c * (seq_t)(m - r) / (seq_t)(r + 1);
        }
        Qp += Rp / mm;
        Rp %= mm;
        Qn += Rn / mm;
        Rn %= mm;
        Q = Qp - Qn;
        if (Rp >= Rn) {
            rr = Rp - Rn;
        } else {
            Q -= 1;
            rr = Rp + mm - Rn;
        }
        /* b(m) = Q*m + rr */
        A188489_b[m] = Q * mm + rr;
        S = 0;
        for (k = 1; k < m; k++)
            S += A188489_b[k] * A188489_f[m - k];
        Sq = S / mm;
        Sr = S % mm;
        A188489_f[m] = Q + Sq + (rr + Sr) / mm;
        A188489_cnt = m + 1;
    }
    return A188489_f[n];
}
