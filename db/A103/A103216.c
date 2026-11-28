/*
 * A103216  Members of A103215 not in A008784.
 * https://oeis.org/A103216
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th number k congruent to {1,2,5,10,13,17} mod 24
 *            (A103215) that is not in A008784 (k has a prime factor == 3 mod
 *            4, or 4 | k); found by search
 * Range:     u8 n <= 12, u16 n <= 52, u32 n <= 52, u64 n <= 52, u128 n <= 52,
 *            big any n
 * Validated: partial, pass, 52 terms through n = 52 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

/* A103215 term by 1-based index, as uint64_t */
static uint64_t A103215_a(uint64_t n) {
    static const uint64_t residues[6] = {1, 2, 5, 10, 13, 17};
    return residues[(n - 1) % 6] + 24ULL * ((n - 1) / 6);
}

/* membership in A008784 */
static bool A008784_member(uint64_t x) {
    if ((x & 1ULL) == 0) {
        x >>= 1;
        if ((x & 1ULL) == 0) return false;
    }
    uint64_t t = x;
    for (uint64_t d = 3; d * d <= t; d += 2) {
        if (t % d == 0) {
            if ((d & 3ULL) != 1ULL) return false;
            while (t % d == 0) t /= d;
        }
    }
    if (t > 1 && (t & 3ULL) != 1ULL) return false;
    return true;
}

seq_t a(idx_t n) {
    static uint64_t cnt = 0;    /* number of results found so far */
    static uint64_t pos = 0;    /* last A103215 index examined */
    static uint64_t last = 0;   /* last result value */

    if (n == 0) return (seq_t)0;
    if ((uint64_t)n < cnt) {    /* restart if going backwards */
        cnt = 0;
        pos = 0;
        last = 0;
    }
    if ((uint64_t)n == cnt) return (seq_t)last;
    while (cnt < (uint64_t)n) {
        ++pos;
        uint64_t v = A103215_a(pos);
        if (!A008784_member(v)) {
            ++cnt;
            last = v;
        }
    }
    return (seq_t)last;
}
