/*
 * A120768  Partial sums of A120405.
 * https://oeis.org/A120768
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} b(k), where b(1) = 1 and, for k > 1, b(k) =
 *            m*b(m) with m = k - L and L the largest power of 2 less than k
 *            (b = A120405)
 * Range:     u8 n <= 24, u16 n <= 90, u32 n <= 495, u64 n <= 2000,
 *            u128 n <= 2000, big any n
 * Validated: full, pass, 2000 terms through n = 2000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A120768_b = NULL;
static seq_t *A120768_s = NULL;
static idx_t A120768_size = 0;
static idx_t A120768_cap = 0;

seq_t a(idx_t n) {
    if (n > A120768_size) {
        if (n + 1 > A120768_cap) {
            idx_t nc = n + 1;
            if (nc < 2 * A120768_cap) nc = 2 * A120768_cap;
            if (A120768_b == NULL) {
                A120768_b = mem_new(seq_t, (size_t)nc);
                A120768_s = mem_new(seq_t, (size_t)nc);
            } else {
                A120768_b = mem_resize(seq_t, A120768_b, (size_t)nc);
                A120768_s = mem_resize(seq_t, A120768_s, (size_t)nc);
            }
            A120768_cap = nc;
        }
        for (idx_t i = A120768_size + 1; i <= n; ++i) {
            if (i == 1) {
                A120768_b[1] = (seq_t)1;
                A120768_s[1] = (seq_t)1;
            } else {
                idx_t l = 1;
                while ((l << 1) < i) l <<= 1;
                idx_t m = i - l;
                A120768_b[i] = (seq_t)m * A120768_b[m];
                A120768_s[i] = A120768_s[i - 1] + A120768_b[i];
            }
        }
        A120768_size = n;
    }
    return A120768_s[n];
}
