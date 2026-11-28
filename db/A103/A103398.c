/*
 * A103398  Semiprimes in A103378.
 * https://oeis.org/A103398
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = n-th semiprime that is a term of A103378, where
 *            A103378(n) = A103378(n-10) + A103378(n-11), A103378(1..11) = 1.
 *            Computed by generating A103378 in order (it is nondecreasing),
 *            skipping repeats, and testing each value for being a semiprime
 *            by trial division
 * Range:     u8 n <= 12, u16 n <= 23, u32 n <= 37, u64 n <= 37, u128 n <= 37,
 *            big any n
 * Validated: partial, pass, 37 terms through n = 37 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"

static int sp_is_semiprime(seq_t x)
{
    if (x < 4) return 0;
    for (seq_t d = 2; d * d <= x; d += (d == 2 ? 1 : 2)) {
        if (x % d == 0) {
            seq_t q = x / d;
            /* q is prime iff it has no factor >= d (d is x's smallest factor) */
            for (seq_t e = d; e * e <= q; e += (e == 2 ? 1 : 2)) {
                if (q % e == 0) return 0;
            }
            return 1;
        }
    }
    return 0;
}

seq_t a(idx_t n)
{
    static seq_t *res = NULL;
    static idx_t res_cnt = 0, res_cap = 0;
    static seq_t *w = NULL;
    static idx_t k = 12;
    static seq_t last = 1;

    if (w == NULL) {
        w = mem_new(seq_t, 11);
        for (int i = 0; i < 11; i++) w[i] = (seq_t)1;
    }

    while (res_cnt < n) {
        int s = (int)(k % 11);
        int s1 = (int)((k + 1) % 11);
        seq_t v = w[s1] + w[s];
        w[s] = v;
        k++;
        if (v != last) {
            last = v;
            if (sp_is_semiprime(v)) {
                if (res_cnt >= res_cap) {
                    idx_t nc = res_cap ? res_cap * 2 : 64;
                    if (res == NULL) res = mem_new(seq_t, nc);
                    else res = mem_resize(seq_t, res, nc);
                    res_cap = nc;
                }
                res[res_cnt++] = v;
            }
        }
    }
    return res[n - 1];
}
