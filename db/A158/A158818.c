/*
 * A158818  Number of partitions of A006003(n).
 * https://oeis.org/A158818
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000041(A006003(n)), A006003(n) = n*(n^2+1)/2; partitions
 *            via Euler's pentagonal recurrence, p(0)=1
 * Range:     u8 n <= 3, u16 n <= 4, u32 n <= 6, u64 n <= 9, u128 n <= 14,
 *            big any n
 * Validated: partial, pass, 12 terms through n = 14 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *p41_memo = NULL;
static size_t p41_cap = 0;
static size_t p41_len = 0;

static seq_t A000041_a(size_t n)
{
    size_t need = n + 1;
    if (need > p41_cap) {
        size_t cap = p41_cap ? p41_cap : 64;
        while (cap < need) cap *= 2;
        seq_t *m = mem_new(seq_t, cap);
        size_t i;
        for (i = 0; i < p41_len; i++) m[i] = p41_memo[i];
        if (p41_memo) mem_free(p41_memo);
        p41_memo = m;
        p41_cap = cap;
    }
    while (p41_len < need) {
        size_t m = p41_len;
        seq_t pos = 0, neg = 0;
        if (m == 0) {
            pos = 1;
        } else {
            size_t k;
            for (k = 1;; k++) {
                size_t g1 = k * (3 * k - 1) / 2;
                size_t g2 = k * (3 * k + 1) / 2;
                if (g1 > m) break;
                if (k & 1) {
                    pos += p41_memo[m - g1];
                    if (g2 <= m) pos += p41_memo[m - g2];
                } else {
                    neg += p41_memo[m - g1];
                    if (g2 <= m) neg += p41_memo[m - g2];
                }
            }
        }
        p41_memo[m] = pos - neg;
        p41_len++;
    }
    return p41_memo[n];
}

seq_t a(idx_t n)
{
    uint64_t x = (uint64_t)n;
    uint64_t x2 = x * x;
    uint64_t m;
    if (x % 2 == 0) m = (x / 2) * (x2 + 1);
    else m = x * ((x2 + 1) / 2);
    return A000041_a((size_t)m);
}
