/*
 * A117923  A055265(A055265(n)).
 * https://oeis.org/A117923
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A055265(A055265(n)); A055265: a(1)=1, a(n) = least unused
 *            positive k with k + a(n-1) prime (greedy search)
 * Range:     u8 n <= 72, u16 n <= 72, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 72 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>
#include "../utils/mem.h"

static bool A055265_isp(seq_t n)
{
    if (n < (seq_t)2) return false;
    if (n % (seq_t)2 == 0) return n == (seq_t)2;
    for (seq_t d = 3; d * d <= n; d += 2)
        if (n % d == 0) return false;
    return true;
}

static seq_t *A055265_seq = NULL;
static size_t A055265_len = 0, A055265_alloc = 0;
static unsigned char *A055265_used = NULL;
static size_t A055265_used_alloc = 0;
static size_t A055265_minu = 1;

static void A055265_ensure_used(size_t needed)
{
    if (needed <= A055265_used_alloc) return;
    size_t na = A055265_used_alloc ? A055265_used_alloc * 2 : 256;
    while (na < needed) na <<= 1;
    unsigned char *t = (unsigned char *)realloc(A055265_used, na);
    memset(t + A055265_used_alloc, 0, na - A055265_used_alloc);
    A055265_used = t;
    A055265_used_alloc = na;
}

static void A055265_ensure_seq(size_t needed)
{
    if (needed <= A055265_alloc) return;
    size_t na = A055265_alloc ? A055265_alloc * 2 : 256;
    while (na < needed) na <<= 1;
    A055265_seq = mem_resize(seq_t, A055265_seq, na);
    A055265_alloc = na;
}

static seq_t A055265_a(idx_t n)
{
    size_t up_to = (size_t)n;
    if (up_to == 0) return (seq_t)0;
    if (A055265_len == 0) {
        A055265_ensure_seq(1);
        A055265_seq[0] = (seq_t)1;
        A055265_len = 1;
        A055265_ensure_used(4);
        A055265_used[1] = 1;
        A055265_minu = 2;
    }
    while (A055265_len < up_to) {
        size_t i = A055265_len;
        seq_t prev = A055265_seq[i - 1];
        size_t c = A055265_minu;
        for (;;) {
            A055265_ensure_used(c + 2);
            if (!A055265_used[c] && A055265_isp(prev + (seq_t)c)) break;
            ++c;
        }
        A055265_ensure_seq(i + 1);
        A055265_seq[i] = (seq_t)c;
        A055265_used[c] = 1;
        while (A055265_minu < A055265_used_alloc && A055265_used[A055265_minu])
            ++A055265_minu;
        A055265_ensure_used(A055265_minu + 2);
        A055265_len = i + 1;
    }
    return A055265_seq[up_to - 1];
}

seq_t a(idx_t n)
{
    seq_t inner = A055265_a(n);
    return A055265_a((idx_t)(unsigned long long)inner);
}
