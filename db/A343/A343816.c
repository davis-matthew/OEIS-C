/*
 * A343816  a(n) is the least start of exactly n consecutive odd numbers that
 *          are cyclic numbers (A003277).
 * https://oeis.org/A343816
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, fini, full
 * Formula:   a(n) = least odd m such that m, m+2, ..., m+2(n-1) are all
 *            cyclic (A003277) and m-2, m+2n are not; found by a search,
 *            finite for n <= 8
 * Range:     u8 n <= 5, u16 n <= 8, u32 n <= 8, u64 n <= 8, u128 n <= 8,
 *            big any n
 * Validated: partial, pass, 8 terms through n = 8 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A343816_is_cyclic(uint64_t m) {
    if (m == 1) return true;
    uint64_t f[64];
    int c = 0;
    uint64_t t = m;
    if (t % 2 == 0) {
        f[c++] = 2;
        t /= 2;
        if (t % 2 == 0) return false;
    }
    for (uint64_t p = 3; p * p <= t; p += 2) {
        if (t % p == 0) {
            f[c++] = p;
            t /= p;
            if (t % p == 0) return false;
        }
    }
    if (t > 1) f[c++] = t;
    for (int i = 0; i < c; i++) {
        uint64_t q = f[i] - 1;
        for (int j = 0; j < c; j++) {
            if (i != j && q % f[j] == 0) return false;
        }
    }
    return true;
}

seq_t a(idx_t n) {
    static uint64_t first[9];
    static bool done = false;
    if (n < 1 || n > 8) return (seq_t)0;
    if (!done) {
        int found = 0;
        uint64_t run = 0, start = 0;
        for (uint64_t m = 1; m < 400000000ULL && found < 8; m += 2) {
            if (A343816_is_cyclic(m)) {
                if (run == 0) start = m;
                run++;
            } else {
                if (run >= 1 && run <= 8 && first[run] == 0) {
                    first[run] = start;
                    found++;
                }
                run = 0;
            }
        }
        done = true;
    }
    return (seq_t)first[n];
}
