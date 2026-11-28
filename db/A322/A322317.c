/*
 * A322317  Ordinal transform of A322316.
 * https://oeis.org/A322317
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = #{k <= n : A322316(k) = A322316(n)} (ordinal transform,
 *            counted directly)
 * Range:     u8 n <= 766, u16 n <= 19683, u32 n <= 19683, u64 n <= 19683,
 *            u128 n <= 19683, big any n
 * Validated: full, pass, 19683 terms through n = 19683 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A322316_val(uint64_t n) {
    uint64_t t = n;
    unsigned v2 = 0, v3 = 0;
    while ((t & 1ULL) == 0ULL) { t >>= 1; v2++; }
    t = n;
    while (t % 3ULL == 0ULL) { t /= 3; v3++; }
    unsigned lo = v2 < v3 ? v2 : v3;
    unsigned hi = v2 < v3 ? v3 : v2;

    uint64_t F = 1;
    for (unsigned i = 0; i < hi; i++) F *= 2;
    for (unsigned i = 0; i < lo; i++) F *= 3;

    uint64_t count = 0;
    uint64_t s6 = 1;
    for (;;) {
        uint64_t v = s6;
        for (;;) {
            if (v > F) break;
            count++;
            if (v > F / 2) break;
            v *= 2;
        }
        if (s6 > F / 6) break;
        s6 *= 6;
    }
    return count;
}

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)0;
    uint64_t target = A322316_val((uint64_t)n);
    uint64_t c = 0;
    for (uint64_t k = 1; k <= (uint64_t)n; k++) {
        if (A322316_val(k) == target) c++;
    }
    return (seq_t)c;
}
