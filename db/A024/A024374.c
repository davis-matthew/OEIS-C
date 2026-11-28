/*
 * A024374  a(n) = s(1)t(n) + s(2)t(n-1) + ... + s(k)t(n+1-k), where k = [
 *          (n+1)/2 ], s = A023532, t = A001950 (upper Wythoff sequence).
 * https://oeis.org/A024374
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..k} s(i)*t(n+1-i), k = floor((n+1)/2), s =
 *            A023532, t(m) = m + floor((m + sqrt(5*m^2))/2)
 * Range:     u8 n <= 7, u16 n <= 53, u32 n <= 53, u64 n <= 53, u128 n <= 53,
 *            big any n
 * Validated: partial, pass, 53 terms through n = 53 (2026-11-21)
 * Helpers:   is_square, isqrt_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/isqrt_seq.h"
#include "../utils/is_square.h"

static seq_t A001950_a(seq_t m) {
    seq_t s = isqrt_seq(5 * m * m);
    return m + (m + s) / 2;
}

static seq_t A023532_a(seq_t i) {
    return is_square(8 * i + 9) ? (seq_t)0 : (seq_t)1;
}

seq_t a(idx_t n) {
    seq_t N = (seq_t)n;
    seq_t k = (N + 1) / 2;
    seq_t sum = 0;
    for (seq_t i = 1; i <= k; i++) {
        if (A023532_a(i) != 0)
            sum += A001950_a(N + 1 - i);
    }
    return sum;
}
