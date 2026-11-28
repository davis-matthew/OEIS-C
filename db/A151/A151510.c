/*
 * A151510  The triangle in A151338 read by rows upwards.
 * https://oeis.org/A151510
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl, easy
 * Formula:   T(r,k) = number of set partitions of [r] into k blocks of size
 *            at most 5, T(0,0) = 1, T(r,0) = 0 for r > 0, T(r,k) =
 *            Sum_{s=1..min(5,r)} binomial(r-1,s-1) * T(r-s,k-1); a(n) = T(r,
 *            r-p) where n = r*(r+1)/2 + p, 0 <= p <= r (rows read upwards)
 * Range:     u8 n <= 30, u16 n <= 65, u32 n <= 65, u64 n <= 65, u128 n <= 65,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 65 (2026-11-21)
 * Helpers:   binomial, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include "../utils/mem.h"
#include "../utils/binomial.h"

seq_t a(idx_t n)
{
    idx_t r = 0;
    idx_t rem = n;
    while (rem > r) {
        rem -= r + 1;
        r++;
    }
    idx_t p = rem;
    idx_t k = r - p;

    size_t W = (size_t)k + 1;
    size_t H = (size_t)r + 1;
    seq_t *T = mem_new(seq_t, W * H);
    T[0] = 1;
    for (idx_t i = 1; i <= r; i++) {
        T[(size_t)i * W] = 0;
        for (idx_t j = 1; j <= k; j++) {
            seq_t acc = 0;
            for (idx_t s = 1; s <= 5 && s <= i; s++) {
                seq_t prev = T[(size_t)(i - s) * W + (size_t)(j - 1)];
                if (prev != 0)
                    acc += binomial(i - 1, s - 1) * prev;
            }
            T[(size_t)i * W + (size_t)j] = acc;
        }
    }
    seq_t res = T[(size_t)r * W + (size_t)k];
    mem_free(T);
    return res;
}
