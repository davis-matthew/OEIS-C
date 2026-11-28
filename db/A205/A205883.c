/*
 * A205883  Length of n-th run of A205600(n).
 * https://oeis.org/A205883
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 2 + Sum_{k=1..n} A205600(k)*(k-1), where A205600(1)=1,
 *            A205600(2)=2, and for n>=2 the n-th run is A205600(n) copies of
 *            [A205600(1..n-1)]
 * Range:     u8 n <= 20, u16 n <= 71, u32 n <= 71, u64 n <= 71, u128 n <= 71,
 *            big any n
 * Validated: partial, pass, 71 terms through n = 71 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t *A205600_seq = NULL;
static size_t A205600_cap = 0;
static idx_t A205600_len = 0;
static idx_t A205600_next = 2;

static void A205600_grow(size_t need)
{
    if (A205600_cap >= need) return;
    size_t newcap = A205600_cap ? A205600_cap * 2 : 16;
    while (newcap < need) newcap <<= 1;
    seq_t *p = mem_resize(seq_t, A205600_seq, (newcap + 1));
    if (!p) abort();
    A205600_seq = p;
    A205600_cap = newcap;
}

static seq_t A205600_a(idx_t n)
{
    if (n == 0) return 0;
    if (!A205600_seq) {
        A205600_grow(16);
        A205600_seq[1] = 1;
        A205600_seq[2] = 2;
        A205600_len = 2;
        A205600_next = 2;
    }
    while (A205600_len < n) {
        idx_t copies = (idx_t)A205600_seq[A205600_next];
        for (idx_t c = 0; c < copies; ++c) {
            for (idx_t i = 1; i < A205600_next; ++i) {
                ++A205600_len;
                if (A205600_len > A205600_cap) A205600_grow(A205600_len);
                A205600_seq[A205600_len] = A205600_seq[i];
            }
        }
        ++A205600_next;
    }
    return A205600_seq[n];
}

seq_t a(idx_t n)
{
    seq_t s = 2;
    for (idx_t k = 1; k <= n; ++k) {
        s += A205600_a(k) * (seq_t)(k - 1);
    }
    return s;
}
