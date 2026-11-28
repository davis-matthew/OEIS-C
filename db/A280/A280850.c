/*
 * A280850  Irregular triangle read by rows in which row n is constructed with
 *          an algorithm using the n-th row of triangle A196020 (see Comments
 *          for precise definition).
 * https://oeis.org/A280850
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   row n of A196020 is built from T(n,k)=2*((n-k(k+1)/2)/k+1)-1
 *            when k | (n-k(k+1)/2), else 0, for k=1..L(n). For each
 *            even-indexed positive term y (left to right), pair it with the
 *            nearest earlier unused positive odd-indexed term x, and replace
 *            both by (x-y)/2. a(n) is the n-th term of the concaten...
 * Range:     u8 n <= 94, u16 n <= 94, u32 n <= 94, u64 n <= 94, u128 n <= 94,
 *            big any n
 * Validated: partial, pass, 94 terms through n = 94 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    idx_t cum = 0, m = 1, L = 1;
    for (;;) {
        while ((L + 1) * (L + 2) / 2 <= m) L++;
        if (n <= cum + L) break;
        cum += L;
        m++;
    }
    idx_t off = n - cum; /* 1..L */
    seq_t *orig = mem_new(seq_t, L + 2);
    seq_t *res = mem_new(seq_t, L + 2);
    seq_t *used = mem_new(seq_t, L + 2);
    for (idx_t k = 1; k <= L; k++) {
        idx_t d = m - k * (k + 1) / 2;
        seq_t v = 0;
        if (d % k == 0) v = (seq_t)2 * (seq_t)(d / k + 1) - 1;
        orig[k] = v;
        res[k] = v;
    }
    for (idx_t j = 2; j <= L; j += 2) {
        if (orig[j] <= 0) continue;
        idx_t i = j - 1;
        bool found = false;
        for (;;) {
            if (orig[i] > 0 && used[i] == 0) { found = true; break; }
            if (i <= 2) break;
            i -= 2;
        }
        if (found) {
            used[i] = 1;
            seq_t val = (orig[i] - orig[j]) / 2;
            res[i] = val;
            res[j] = val;
        }
    }
    seq_t r = res[off];
    mem_free(orig);
    mem_free(res);
    mem_free(used);
    return r;
}
