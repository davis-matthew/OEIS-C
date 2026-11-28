/*
 * A289617  a(n) = A005187(A001222(n)).
 * https://oeis.org/A289617
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A005187(A001222(n)), where A005187(k) = 2k - (number of
 *            1's in binary expansion of k)
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static unsigned A289617_bigomega(idx_t n) {
    unsigned count = 0;
    idx_t t = n;
    while (t > 1 && (t & 1) == 0) {
        count++;
        t >>= 1;
    }
    for (idx_t i = 3; i <= t / i; i += 2) {
        while (t % i == 0) {
            count++;
            t /= i;
        }
    }
    if (t > 1) count++;
    return count;
}

static seq_t A289617_A005187(unsigned k) {
    seq_t result = 0;
    seq_t power = (seq_t)k;
    while (power > 0) {
        result += power;
        power >>= 1;
    }
    return result;
}

seq_t a(idx_t n) {
    if (n <= 1) return 0;
    return A289617_A005187(A289617_bigomega(n));
}
