/*
 * A071827  Concatenate first n terms of A007770 in reverse order.
 * https://oeis.org/A071827
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, base, nonn, less
 * Formula:   a(n) = concatenation of h(n),h(n-1),...,h(1) where h(k) =
 *            A007770(k) is the k-th happy number (found by search)
 * Range:     u8 n <= 2, u16 n <= 3, u32 n <= 6, u64 n <= 10, u128 n <= 16,
 *            big any n
 * Validated: partial, pass, 16 terms through n = 16 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static uint64_t A071827_ssd(uint64_t x) {
    uint64_t s = 0;
    while (x > 0) {
        uint64_t d = x % 10;
        s += d * d;
        x /= 10;
    }
    return s;
}

static bool A071827_happy(uint64_t x) {
    uint64_t slow = x, fast = x;
    while (1) {
        slow = A071827_ssd(slow);
        if (slow == 1) return true;
        fast = A071827_ssd(fast);
        if (fast == 1) return true;
        fast = A071827_ssd(fast);
        if (fast == 1) return true;
        if (slow == fast) return false;
    }
}

seq_t a(idx_t n) {
    seq_t result = 0;
    seq_t pw = 1;
    idx_t count = 0;
    uint64_t cand = 0;
    while (count < n) {
        cand++;
        if (A071827_happy(cand)) {
            count++;
            uint64_t m = 10;
            while (m <= cand) m *= 10;
            result = (seq_t)cand * pw + result;
            pw = pw * (seq_t)m;
        }
    }
    return result;
}
