/*
 * A129632  Partial sums of A063882.
 * https://oeis.org/A129632
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} b(k), where b = A063882: b(n) = b(n -
 *            b(n-1)) + b(n - b(n-4)), b(1) = b(2) = b(3) = b(4) = 1
 * Range:     u8 n <= 29, u16 n <= 60, u32 n <= 60, u64 n <= 60, u128 n <= 60,
 *            big any n
 * Validated: partial, pass, 60 terms through n = 60 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A129632_b = NULL;   /* A063882 values, 1-based */
static seq_t *A129632_s = NULL;   /* partial sums, 1-based */
static size_t A129632_cap = 0;
static idx_t A129632_max = 0;

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    if (n > A129632_max) {
        size_t need = (size_t)n + 1;
        if (A129632_cap < need) {
            size_t nc = A129632_cap ? A129632_cap : 64;
            while (nc < need) nc <<= 1;
            seq_t *nb = mem_resize(seq_t, A129632_b, nc);
            if (nb == NULL) abort();
            A129632_b = nb;
            seq_t *ns = mem_resize(seq_t, A129632_s, nc);
            if (ns == NULL) abort();
            A129632_s = ns;
            A129632_cap = nc;
        }
        for (idx_t i = A129632_max + 1; i <= n; ++i) {
            seq_t v;
            if (i <= 4) {
                v = (seq_t)1;
            } else {
                seq_t p1 = A129632_b[(size_t)(i - 1)];
                seq_t p4 = A129632_b[(size_t)(i - 4)];
                seq_t t1 = 0, t4 = 0;
                if (p1 >= (seq_t)1 && p1 <= (seq_t)(i - 1))
                    t1 = A129632_b[(size_t)(i - (idx_t)p1)];
                if (p4 >= (seq_t)1 && p4 <= (seq_t)(i - 1))
                    t4 = A129632_b[(size_t)(i - (idx_t)p4)];
                v = t1 + t4;
            }
            A129632_b[(size_t)i] = v;
            A129632_s[(size_t)i] = (i == 1 ? (seq_t)0 : A129632_s[(size_t)(i - 1)]) + v;
        }
        A129632_max = n;
    }
    return A129632_s[(size_t)n];
}
