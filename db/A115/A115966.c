/*
 * A115966  Inverse permutation to sequence A094077.
 * https://oeis.org/A115966
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = k such that A094077(k) = n; A094077(1)=1,
 *            A094077(k)=A094077(k-1)+k for even k, A094077(k)=least unused
 *            positive integer for odd k>1. Computed by simulation
 * Range:     u8 n <= 72, u16 n <= 72, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 72 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    seq_t target = (seq_t)n;
    size_t cap = 16, len = 0, j = 0;
    seq_t *E = mem_new(seq_t, cap);
    seq_t last = 1, m = 1;
    idx_t result = 1;
    if (target != (seq_t)1) {
        for (idx_t i = 2;; ++i) {
            seq_t v;
            if ((i & 1) == 0) {
                v = last + (seq_t)i;
                if (len == cap) {
                    cap <<= 1;
                    E = mem_resize(seq_t, E, cap);
                }
                E[len++] = v;
            } else {
                seq_t cand = m + 1;
                for (;;) {
                    while (j < len && E[j] < cand) ++j;
                    if (j < len && E[j] == cand) { ++cand; continue; }
                    break;
                }
                m = cand;
                v = cand;
            }
            last = v;
            if (v == target) { result = i; break; }
        }
    }
    mem_free(E);
    return (seq_t)result;
}
