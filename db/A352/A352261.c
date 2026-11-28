/*
 * A352261  Integers that need 3 iterations of the map x->A352172(x) to reach
 *          1.
 * https://oeis.org/A352261
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th integer k such that exactly 3 iterations of x ->
 *            A352172(x) (product of cubes of nonzero digits) take k to 1;
 *            found by linear search
 * Range:     u8 none, u16 n <= 5, u32 n <= 34, u64 n <= 56, u128 n <= 56,
 *            big any n
 * Validated: partial, pass, 56 terms through n = 56 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A352172_a(seq_t n) {
    seq_t prod = 1;
    while (n > 0) {
        unsigned d = (unsigned)(n % 10);
        if (d != 0) {
            seq_t cube = (seq_t)d * (seq_t)d * (seq_t)d;
            prod *= cube;
        }
        n /= 10;
    }
    return prod;
}

static int steps_to_one_capped(seq_t x) {
    int s = 0;
    while (x != 1 && s < 4) {
        x = A352172_a(x);
        s++;
    }
    return (x == 1) ? s : 99;
}

seq_t a(idx_t n) {
    idx_t count = 0;
    seq_t k = 0;
    while (count < n) {
        k++;
        if (steps_to_one_capped(k) == 3) count++;
    }
    return k;
}
