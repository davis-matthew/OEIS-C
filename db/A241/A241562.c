/*
 * A241562  Duplicate of A071562.
 * https://oeis.org/A241562
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = n-th integer m>0 having a divisor d with d <= m/d <= 2d
 *            (search, tested on successive integers)
 * Range:     i8 n <= 51, i16 n <= 63, i32 n <= 63, i64 n <= 63, i128 n <= 63,
 *            big any n
 * Validated: partial, pass, 63 terms through n = 63 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static bool A241562_has(seq_t n) {
    seq_t d;
    seq_t k;
    for (d = 1; ; ++d) {
        k = n / d;
        if (d > k) break;
        if (n % d == 0 && k <= d * 2) return true;
    }
    return false;
}

static seq_t *A241562_arr = NULL;
static idx_t A241562_len = 0;
static size_t A241562_cap = 0;
static seq_t A241562_next = 1;

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)0;
    while (A241562_len < n) {
        if (A241562_has(A241562_next)) {
            if ((size_t)A241562_len + 1 > A241562_cap) {
                size_t nc = A241562_cap ? A241562_cap * 2 : 64;
                seq_t *t = mem_resize(seq_t, A241562_arr, nc);
                if (!t) abort();
                A241562_arr = t;
                A241562_cap = nc;
            }
            A241562_arr[A241562_len++] = A241562_next;
        }
        ++A241562_next;
    }
    return A241562_arr[n - 1];
}
