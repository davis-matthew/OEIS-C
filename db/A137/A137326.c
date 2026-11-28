/*
 * A137326  a(n) = sqrt(A139033(n)).
 * https://oeis.org/A137326
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = sqrt(A139033(n)); search: a(1)=1, a(n)=least k>a(n-1)
 *            with a(1)^2+...+a(n)^2 prime
 * Range:     u8 n <= 3, u16 n <= 11, u32 n <= 52, u64 n <= 52, u128 n <= 52,
 *            big any n
 * Validated: partial, pass, 52 terms through n = 52 (2026-11-21)
 * Helpers:   is_prime_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/is_prime_seq.h"

#define A137326_CAP 8192

seq_t a(idx_t n)
{
    static seq_t vals[A137326_CAP];
    static seq_t sum;
    static idx_t have = 0;

    if (n >= 1 && n <= have && n <= A137326_CAP)
        return vals[n - 1];

    seq_t s;
    seq_t prev;
    idx_t i;
    if (n <= A137326_CAP && have >= 1) {
        s = sum;
        prev = vals[have - 1];
        i = have + 1;
    } else if (n <= A137326_CAP) {
        s = 1;
        prev = 1;
        vals[0] = 1;
        sum = 1;
        have = 1;
        i = 2;
    } else {
        s = 1;
        prev = 1;
        i = 2;
    }

    for (; i <= n; ++i) {
        seq_t k = prev + 1;
        while (true) {
            seq_t t = s + k * k;
            if (is_prime_seq(t)) {
                s = t;
                break;
            }
            ++k;
        }
        prev = k;
        if (i <= A137326_CAP) {
            vals[i - 1] = k;
            sum = s;
            have = i;
        }
    }
    return prev;
}
