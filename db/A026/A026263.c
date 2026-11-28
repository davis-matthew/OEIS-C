/*
 * A026263  a(n) = |s(n) - n|, where s = A026262.
 * https://oeis.org/A026263
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = |s(n) - n| where s = A026262, the involution swapping
 *            floor(k*sqrt(5)) and floor(k*(5+sqrt(5))/4) for k >= 1
 * Range:     u8 n <= 74, u16 n <= 74, u32 n <= 74, u64 n <= 74, u128 n <= 74,
 *            big any n
 * Validated: partial, pass, 74 terms through n = 74 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static inline idx_t A026263_max_idx(idx_t a, idx_t b) { return a > b ? a : b; }

static inline idx_t A026263_max3_idx(idx_t a, idx_t b, idx_t c) {
    return A026263_max_idx(A026263_max_idx(a, b), c);
}

/* floor sqrt of a 128-bit value */
static inline idx_t A026263_isqrt_u128(__int128 x) {
    idx_t low = 0, high = (idx_t)~0ULL;
    idx_t res = 0;
    while (low <= high) {
        idx_t mid = low + ((high - low) >> 1);
        __int128 sq = (__int128)mid * mid;
        if (sq <= x) {
            res = mid;
            low = mid + 1;
        } else {
            if (mid == 0) break;
            high = mid - 1;
        }
    }
    return res;
}

static seq_t *A026263_perm = NULL;
static size_t A026263_cap = 0;
static idx_t A026263_last_k = 0;

static void A026263_enlarge_to(size_t idx) {
    if (idx < A026263_cap) return;
    size_t new_cap = idx + 1;
    A026263_perm = mem_resize(seq_t, A026263_perm, new_cap);
    for (size_t i = A026263_cap; i < new_cap; ++i) A026263_perm[i] = 0;
    A026263_cap = new_cap;
}

static idx_t A026263_floor_k_sqrt5(idx_t k) {
    return A026263_isqrt_u128((__int128)5 * k * k);
}

static idx_t A026263_floor_k_kasym(idx_t k) {
    idx_t s = A026263_floor_k_sqrt5(k);
    return (5 * k + s) / 4;
}

static void A026263_generate_next(void) {
    ++A026263_last_k;
    idx_t x = A026263_floor_k_sqrt5(A026263_last_k);
    idx_t y = A026263_floor_k_kasym(A026263_last_k);
    A026263_enlarge_to((size_t)A026263_max3_idx(x, y, A026263_last_k));
    A026263_perm[x] = (seq_t)y;
    A026263_perm[y] = (seq_t)x;
}

static seq_t A026262_a(idx_t n) {
    if (n < 1) return 0;
    if (A026263_perm == NULL) A026263_enlarge_to(1);
    A026263_enlarge_to((size_t)n);
    while (A026263_perm[(size_t)n] == 0) A026263_generate_next();
    return A026263_perm[(size_t)n];
}

seq_t a(idx_t n) {
    seq_t s = A026262_a(n);
    seq_t m = (seq_t)n;
    if (s >= m) return s - m;
    return m - s;
}
