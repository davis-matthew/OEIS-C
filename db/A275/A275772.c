/*
 * A275772  Average values of different permutations of digits of A275945(n).
 * https://oeis.org/A275772
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, easy, look, nonn
 * Formula:   a(n) = S*R(k)/k, where m = A275945(n) has k digits, digit sum S,
 *            R(k) = (10^k-1)/9; m is found by search (k | S*R(k))
 * Range:     u8 n <= 60, u16 n <= 3802, u32 n <= 20000, u64 n <= 20000,
 *            u128 n <= 20000, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A275772_ok(uint64_t v) {
    unsigned k = 0;
    uint64_t S = 0, t = v;
    while (t > 0) { S += t % 10; t /= 10; ++k; }
    if (k == 0) return false;
    uint64_t rep = 0;
    for (unsigned i = 0; i < k; ++i) rep = (rep * 10 + 1) % k;
    return ((S % k) * rep) % k == 0;
}

seq_t a(idx_t n) {
    uint64_t cur = 0;
    idx_t cnt = 0;
    while (cnt < n) {
        ++cur;
        if (A275772_ok(cur)) ++cnt;
    }
    unsigned k = 0;
    uint64_t S = 0, t = cur;
    while (t > 0) { S += t % 10; t /= 10; ++k; }
    seq_t R = 0;
    for (unsigned i = 0; i < k; ++i) R = R * 10 + 1;
    return (R * (seq_t)S) / (seq_t)k;
}
