/*
 * A187417  Rank transform of A003159; complement of A187418.
 * https://oeis.org/A187417
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n + #{k < n : a(k) < A003159(n)}, a(1) = 1 (rank
 *            transform of A003159, computed iteratively)
 * Range:     u8 n <= 77, u16 n <= 77, u32 n <= 77, u64 n <= 77, u128 n <= 77,
 *            big any n
 * Validated: partial, pass, 77 terms through n = 77 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

static uint64_t A003159_count(uint64_t m) {
    uint64_t c = 0;
    while (m > 0) {
        c += (m + 1) / 2;
        m >>= 2;
    }
    return c;
}

static uint64_t A003159_a(uint64_t n) {
    uint64_t lo = n, hi = 2 * n;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        if (A003159_count(mid) >= n)
            hi = mid;
        else
            lo = mid + 1;
    }
    return lo;
}

seq_t a(idx_t n) {
    if (n == 0) return 0;
    seq_t *r = mem_new(seq_t, (size_t)(n + 1));
    if (!r) return 0;
    r[1] = 1;
    size_t cursor = 1;
    seq_t count = 0;
    for (idx_t i = 2; i <= n; ++i) {
        seq_t b = (seq_t)A003159_a((uint64_t)i);
        while (cursor <= (size_t)(i - 1) && r[cursor] < b) {
            ++count;
            ++cursor;
        }
        r[i] = (seq_t)i + count;
    }
    seq_t result = r[n];
    mem_free(r);
    return result;
}
