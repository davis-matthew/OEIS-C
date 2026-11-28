/*
 * A194804  Sum of parts that are visible in one of the three views of the
 *          modular table of partitions version "tree" with n sections.
 * https://oeis.org/A194804
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n + A138880(n-1) + A138880(n) for n >= 2, with A138880(k)
 *            = k*(p(k)-p(k-1)); a(0)=0, a(1)=1
 * Range:     u8 n <= 10, u16 n <= 30, u32 n <= 41, u64 n <= 41, u128 n <= 41,
 *            big any n
 * Validated: partial, pass, 42 terms through n = 41 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *A194804_p = NULL;
static idx_t A194804_max = 0;
static int A194804_init = 0;

static void A194804_ensure(idx_t n)
{
    if (A194804_init && n <= A194804_max) return;
    size_t new_size = (size_t)n + 1;
    seq_t *tmp = mem_resize(seq_t, A194804_p, new_size);
    if (!tmp) abort();
    A194804_p = tmp;
    idx_t start;
    if (!A194804_init) {
        A194804_p[0] = 1;
        A194804_init = 1;
        start = 1;
    } else {
        start = A194804_max + 1;
    }
    for (idx_t i = start; i <= n; ++i) {
        seq_t pos = 0, neg = 0;
        for (idx_t k = 1; ; ++k) {
            idx_t p1 = k * (3 * k - 1) / 2;
            idx_t p2 = k * (3 * k + 1) / 2;
            if (p1 > i) break;
            seq_t v = A194804_p[i - p1];
            if (k & 1) pos += v; else neg += v;
            if (p2 <= i) {
                v = A194804_p[i - p2];
                if (k & 1) pos += v; else neg += v;
            }
        }
        A194804_p[i] = pos - neg;
    }
    if (n > A194804_max) A194804_max = n;
}

/* A138880(k) for k >= 1 */
static seq_t A194804_s(idx_t k)
{
    if (k < 1) return 0;
    return (A194804_p[k] - A194804_p[k - 1]) * (seq_t)k;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if (n == 1) return 1;
    A194804_ensure(n);
    return (seq_t)n + A194804_s(n - 1) + A194804_s(n);
}
