/*
 * A089588  a(n) = A089587(2^n+1) for n >= 0.
 * https://oeis.org/A089588
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, hard, more
 * Formula:   a(n) = A089587(2^n+1); search: smallest k in 1..N-1 maximizing
 *            #{m in 1..N-1 : k^m mod N > k^(m+1) mod N}, N = 2^n+1, a(1)=0
 *            and a(2)=1 in A089587
 * Range:     u8 n <= 9, u16 n <= 12, u32 n <= 12, u64 n <= 12, u128 n <= 12,
 *            big any n
 * Validated: partial, pass, 13 terms through n = 12 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static seq_t A089587_a(idx_t n) {
    if (n == 0) return (seq_t)0;
    if (n == 1) return (seq_t)0;
    if (n == 2) return (seq_t)1;

    uint64_t best_k = 1;
    int64_t best_cnt = -1;

    for (uint64_t k = 1; k < n; ++k) {
        uint64_t r = k;
        int64_t cnt = 0;
        for (uint64_t m = 1; m < n; ++m) {
            uint64_t next = (r * k) % n;
            if (r > next) ++cnt;
            r = next;
        }
        if (cnt > best_cnt) {
            best_cnt = cnt;
            best_k = k;
        }
    }
    return (seq_t)best_k;
}

seq_t a(idx_t n) {
    idx_t N = ((idx_t)1 << n) + 1;
    return A089587_a(N);
}
