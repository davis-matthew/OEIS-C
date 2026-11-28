/*
 * A118089  Smallest m such that A118088(m) = n.
 * https://oeis.org/A118089
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0)=0; for n>0, a(n) = min(3*a(n/3) if 3|n, 3*a(n-1)+1,
 *            3*a(n-2)+2 if n>=2), from A118088(3k)=3*A118088(k),
 *            A118088(3k+1)=A118088(k)+1, A118088(3k+2)=A118088(k)+2
 * Range:     u8 n <= 33, u16 n <= 60, u32 n <= 60, u64 n <= 60, u128 n <= 60,
 *            big any n
 * Validated: partial, pass, 61 terms through n = 60 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    seq_t *f = mem_new(seq_t, (size_t)n + 1);
    f[0] = 0;
    for (idx_t i = 1; i <= n; i++) {
        bool have = false;
        seq_t best = 0;
        {
            seq_t k = f[i - 1];
            seq_t c = k * (seq_t)3 + (seq_t)1;
            if ((c - (seq_t)1) / (seq_t)3 == k) {
                best = c;
                have = true;
            }
        }
        if (i >= 2) {
            seq_t k = f[i - 2];
            seq_t c = k * (seq_t)3 + (seq_t)2;
            if ((c - (seq_t)2) / (seq_t)3 == k) {
                if (!have || c < best) {
                    best = c;
                    have = true;
                }
            }
        }
        if (i % 3 == 0) {
            seq_t k = f[i / 3];
            seq_t c = k * (seq_t)3;
            if (c / (seq_t)3 == k) {
                if (!have || c < best) {
                    best = c;
                    have = true;
                }
            }
        }
        f[i] = best;
    }
    seq_t res = f[n];
    mem_free(f);
    return res;
}
