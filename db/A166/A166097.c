/*
 * A166097  Positions where A166040 obtains distinct new values.
 * https://oeis.org/A166097
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th first occurrence (in order) of a new
 *            value in A166040; computed by incremental search with
 *            memoization
 * Range:     u8 n <= 59, u16 n <= 59, u32 n <= 59, u64 n <= 59, u128 n <= 59,
 *            big any n
 * Validated: partial, pass, 60 terms through n = 59 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

static int A166040_jacobi_symbol(uint64_t a, uint64_t n) {
    if (n == 0) return 0;
    a %= n;
    if (a == 0) return 0;
    int res = 1;
    while (a != 0) {
        while ((a & 1) == 0) {
            a >>= 1;
            uint64_t m8 = n & 7;
            if (m8 == 3 || m8 == 5) res = -res;
        }
        uint64_t tmp = a; a = n; n = tmp;
        if ((a & 3) == 3 && (n & 3) == 3) res = -res;
        a %= n;
    }
    return (n == 1) ? res : 0;
}

static uint64_t A166040_val(uint64_t n)
{
    uint64_t k = 2ULL * n + 1ULL;
    int64_t sum = 0;
    uint64_t zeros = 0;
    for (uint64_t i = 1; i < k; ++i) {
        sum += A166040_jacobi_symbol(i, k);
        if (sum == 0) ++zeros;
    }
    return zeros;
}

static uint64_t *A166097_pos = 0;
static size_t A166097_cnt = 0, A166097_cap = 0;
static unsigned char *A166097_seen = 0;
static uint64_t A166097_seen_cap = 0;
static uint64_t A166097_next = 0;

seq_t a(idx_t n)
{
    while (A166097_cnt <= (size_t)n) {
        uint64_t v = A166040_val(A166097_next);
        if (v >= A166097_seen_cap) {
            uint64_t nc = A166097_seen_cap ? A166097_seen_cap : 64;
            while (nc <= v) nc *= 2;
            A166097_seen = (unsigned char *)realloc(A166097_seen, (size_t)nc);
            memset(A166097_seen + A166097_seen_cap, 0, (size_t)(nc - A166097_seen_cap));
            A166097_seen_cap = nc;
        }
        if (!A166097_seen[v]) {
            A166097_seen[v] = 1;
            if (A166097_cnt == A166097_cap) {
                A166097_cap = A166097_cap ? A166097_cap * 2 : 64;
                A166097_pos = (uint64_t *)realloc(A166097_pos, A166097_cap * sizeof(uint64_t));
            }
            A166097_pos[A166097_cnt++] = A166097_next;
        }
        ++A166097_next;
    }
    return (seq_t)A166097_pos[(size_t)n];
}
