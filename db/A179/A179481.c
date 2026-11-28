/*
 * A179481  a(n) = 2*t(n)-1 where t(n) is the sequence of records positions of
 *          A179480.
 * https://oeis.org/A179481
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 2*t(n)-1, where t(n) is the n-th position of a strict
 *            record in A179480 (searched incrementally; the period of each
 *            A179480 term is found by Brent cycle detection)
 * Range:     u8 n <= 31, u16 n <= 56, u32 n <= 56, u64 n <= 56, u128 n <= 56,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 56 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static idx_t A179481_oph(idx_t v)
{
    v >>= 1;
    while ((v & 1) == 0) v >>= 1;
    return v;
}

static idx_t A179481_period(idx_t m)
{
    idx_t x0 = A179481_oph(m - 1);
    idx_t tort = x0;
    idx_t hare = A179481_oph(m - x0);
    idx_t power = 1, lam = 1;
    while (tort != hare) {
        if (power == lam) {
            tort = hare;
            power <<= 1;
            lam = 0;
        }
        hare = A179481_oph(m - hare);
        lam++;
    }
    return lam;
}

seq_t a(idx_t n)
{
    static idx_t *rec = NULL;      /* record positions t */
    static idx_t cnt = 0, cap = 0;
    static idx_t next_n = 2;       /* next index to examine */
    static idx_t best = 0;

    if (n < 2) return (seq_t)0;
    idx_t k = n - 1;               /* a(2) is the first term */

    while (cnt < k) {
        idx_t m = 2 * next_n - 1;
        idx_t p = A179481_period(m);
        if (p > best) {
            best = p;
            if (cnt == cap) {
                idx_t nc = cap ? cap * 2 : 64;
                idx_t *tmp = (idx_t *)realloc(rec, (size_t)nc * sizeof(idx_t));
                if (!tmp) abort();
                rec = tmp;
                cap = nc;
            }
            rec[cnt++] = next_n;
        }
        next_n++;
    }
    return (seq_t)2 * (seq_t)rec[k - 1] - 1;
}
