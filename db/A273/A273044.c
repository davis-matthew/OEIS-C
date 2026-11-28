/*
 * A273044  Discriminator of A003095.
 * https://oeis.org/A273044
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k such that the first n terms of A003095 (b(1)=1,
 *            b(i)=b(i-1)^2+1) are pairwise incongruent mod k; found by search
 *            over k >= n, iterating x -> x^2+1 mod k
 * Range:     u8 n <= 33, u16 n <= 6562, u32 n <= 9076, u64 n <= 9098,
 *            u128 n <= 9077, big n <= 9085
 * Validated: full, timeout, 9085 terms through n = 9085 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

seq_t a(idx_t n) {
    static uint32_t *stamp = 0;
    static uint64_t cap = 0;
    static uint32_t id = 0;
    uint64_t k = (uint64_t)n;
    if (k < 1) k = 1;
    for (;; k++) {
        if (k >= cap) {
            uint64_t nc = 2 * k;
            if (nc < 1024) nc = 1024;
            if (stamp) free(stamp);
            stamp = (uint32_t *)calloc((size_t)nc, sizeof(uint32_t));
            cap = nc;
            id = 0;
        }
        id++;
        uint64_t x = 1 % k;
        int ok = 1;
        for (idx_t i = 1; i <= n; i++) {
            if (stamp[x] == id) { ok = 0; break; }
            stamp[x] = id;
            x = (x * x + 1) % k;
        }
        if (ok) return (seq_t)k;
    }
}
