/*
 * A109825  Initial terms of groups in the partition of the sequence of
 *          natural numbers A109411.
 * https://oeis.org/A109825
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = first integer of the n-th group in the greedy partition
 *            of the positive integers into consecutive minimal groups with
 *            semiprime sums (A109411); computed by search
 * Range:     u8 n <= 62, u16 n <= 62, u32 n <= 62, u64 n <= 62, u128 n <= 62,
 *            big any n
 * Validated: partial, pass, 62 terms through n = 62 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

static bool A109825_is_semiprime(uint64_t n)
{
    if (n < 4) return false;
    int cnt = 0;
    for (uint64_t p = 2; p * p <= n; ++p) {
        while (n % p == 0) {
            ++cnt;
            n /= p;
            if (cnt > 2) return false;
        }
        if (cnt >= 1 && n == 1) break;
    }
    if (n > 1) ++cnt;
    return cnt == 2;
}

static uint64_t *A109825_starts = NULL;
static uint64_t A109825_len = 0, A109825_cap = 0;
static uint64_t A109825_next = 1;

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    while (A109825_len < n) {
        uint64_t s = A109825_next, b = s;
        for (;; ++b) {
            unsigned __int128 sum = (unsigned __int128)(s + b) * (b - s + 1) / 2;
            if (A109825_is_semiprime((uint64_t)sum)) break;
        }
        if (A109825_len >= A109825_cap) {
            uint64_t nc = A109825_cap ? A109825_cap * 2 : 64;
            uint64_t *t = (uint64_t *)realloc(A109825_starts, nc * sizeof(uint64_t));
            if (!t) abort();
            A109825_starts = t;
            A109825_cap = nc;
        }
        A109825_starts[A109825_len++] = s;
        A109825_next = b + 1;
    }
    return (seq_t)A109825_starts[n - 1];
}
