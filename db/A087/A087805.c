/*
 * A087805  Partial sums of b(k) where {b(k)}_{k>=0} = lim_{n->oo}
 *          {A080578(k)-2k : k=2^n,2^n+1,2^n+2,...}.
 * https://oeis.org/A087805
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} b(k), b(k) = lim_{m->oo} (A080578(2^m+k) -
 *            2(2^m+k)); computed by generating A080578 up to 2^m+n for a
 *            large m, using A080578(1)=1, A080578(k)=A080578(k-1)+1 if k is a
 *            term, else +3
 * Range:     u8 n <= 62, u16 n <= 62, u32 n <= 62, u64 n <= 62, u128 n <= 62,
 *            big any n
 * Validated: partial, pass, 63 terms through n = 62 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A087805_pre = NULL;
static size_t A087805_cap = 0;

static void A087805_build(size_t cap) {
    size_t base = 1024;
    while (base < 64 * (cap + 1)) base *= 2;
    size_t total = base + cap + 1;
    uint64_t *A = (uint64_t *)malloc((total + 2) * sizeof(uint64_t));
    if (A == NULL) return;
    A[1] = 1;
    size_t p = 1;
    for (size_t k = 2; k <= total; k++) {
        while (p < k - 1 && A[p] < (uint64_t)k) p++;
        bool member = (p <= k - 1) && (A[p] == (uint64_t)k);
        A[k] = A[k - 1] + (member ? 1 : 3);
    }
    if (A087805_pre != NULL) mem_free(A087805_pre);
    A087805_pre = mem_new(seq_t, cap + 1);
    seq_t sum = 0;
    for (size_t j = 0; j <= cap; j++) {
        size_t k = base + j;
        long long d = (long long)A[k] - 2 * (long long)k;
        if (d < 0) d = 0;
        sum += (seq_t)d;
        A087805_pre[j] = sum;
    }
    A087805_cap = cap;
    free(A);
}

seq_t a(idx_t n) {
    size_t nn = (size_t)n;
    if (A087805_pre == NULL || nn > A087805_cap) {
        size_t cap = nn * 2;
        if (cap < 64) cap = 64;
        A087805_build(cap);
        if (A087805_pre == NULL) return (seq_t)0;
    }
    return A087805_pre[nn];
}
