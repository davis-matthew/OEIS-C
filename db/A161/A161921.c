/*
 * A161921  The bisection A053445(2n+1).
 * https://oeis.org/A161921
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = A053445(2n+1) = p(2n+3) - 2*p(2n+2) + p(2n+1), p =
 *            partition numbers A000041
 * Range:     u8 n <= 14, u16 n <= 33, u32 n <= 87, u64 n <= 258,
 *            u128 n <= 837, big any n
 * Validated: full, pass, 2501 terms through n = 2500 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t A053445_a(idx_t n)
{
    static seq_t *p = NULL;
    static idx_t max_calc = 0;
    static size_t cap = 0;

    idx_t need = n + 2;
    if (need > max_calc) {
        if (cap <= need) {
            size_t newcap = cap ? cap * 2 : 16;
            while (newcap <= need) newcap *= 2;
            p = mem_resize(seq_t, p, newcap);
            cap = newcap;
        }
        if (max_calc == 0) {
            p[0] = (seq_t)1;
            max_calc = 0;
        }
        for (idx_t m = max_calc + 1; m <= need; ++m) {
            seq_t pos = 0;
            seq_t neg = 0;
            for (idx_t k = 1;; ++k) {
                idx_t g1 = k * ((idx_t)3 * k - 1) / 2;
                if (g1 > m) break;
                if (k & 1) pos += p[m - g1];
                else       neg += p[m - g1];

                idx_t g2 = k * ((idx_t)3 * k + 1) / 2;
                if (g2 > m) continue;
                if (k & 1) pos += p[m - g2];
                else       neg += p[m - g2];
            }
            p[m] = pos - neg;
        }
        max_calc = need;
    }

    seq_t res = p[n + 2] + p[n];
    seq_t twice = p[n + 1];
    twice += twice;
    res -= twice;
    return res;
}

seq_t a(idx_t n)
{
    return A053445_a(2 * n + 1);
}
