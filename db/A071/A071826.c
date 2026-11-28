/*
 * A071826  Concatenate first n terms of A007770.
 * https://oeis.org/A071826
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, base, nonn
 * Formula:   a(n) = concatenation of the first n happy numbers (A007770);
 *            a(n) = a(n-1)*10^digits(h_n) + h_n, computed by search
 * Range:     u8 n <= 2, u16 n <= 3, u32 n <= 6, u64 n <= 11, u128 n <= 13,
 *            big any n
 * Validated: partial, pass, 13 terms through n = 13 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>

static uint64_t A071826_sq(uint64_t x) {
    uint64_t s = 0;
    while (x > 0) {
        uint64_t d = x % 10;
        s += d * d;
        x /= 10;
    }
    return s;
}

static bool A071826_happy(uint64_t x) {
    uint64_t slow = x, fast = x;
    while (1) {
        slow = A071826_sq(slow);
        if (slow == 1) return true;
        fast = A071826_sq(fast);
        if (fast == 1) return true;
        fast = A071826_sq(fast);
        if (fast == 1) return true;
        if (slow == fast) return false;
    }
}

seq_t a(idx_t n) {
    seq_t result = 0;
    uint64_t cand = 0;
    idx_t count = 0;
    while (count < n) {
        cand++;
        if (!A071826_happy(cand)) continue;
        count++;
        uint64_t t = cand;
        while (t > 0) {
            result *= 10;
            t /= 10;
        }
        result += (seq_t)cand;
    }
    return result;
}
