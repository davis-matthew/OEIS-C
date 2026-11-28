/*
 * A092903  Duplicate of A005153.
 * https://oeis.org/A092903
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = n-th practical number, found by search using Stewart's
 *            characterization (a(n) = n-th m with every k <= sigma(m) a sum
 *            of distinct divisors of m)
 * Range:     i8 n <= 25, i16 n <= 25, i32 n <= 25, i64 n <= 25, i128 n <= 25,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 25 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A005153_is_practical(seq_t m) {
    if (m == 1) return true;
    if (m % 2 != 0) return false;

    seq_t remainder = m;
    seq_t sigma_prod = 1;

    seq_t power = 1;
    while (remainder % 2 == 0) {
        power *= 2;
        remainder /= 2;
    }
    sigma_prod = power * 2 - 1;

    for (seq_t p = 3; p * p <= remainder; p += 2) {
        if (remainder % p == 0) {
            if (p > sigma_prod + 1) return false;

            seq_t sigma_pk = 1;
            seq_t pj = 1;
            while (remainder % p == 0) {
                pj *= p;
                remainder /= p;
                sigma_pk += pj;
            }

            sigma_prod *= sigma_pk;
        }
    }

    if (remainder > 1) {
        if (remainder > sigma_prod + 1) return false;
    }

    return true;
}

static seq_t A005153_a(idx_t n) {
    idx_t count = 0;
    seq_t m = 0;

    while (count < n) {
        m++;
        if (A005153_is_practical(m)) {
            count++;
        }
    }

    return m;
}

seq_t a(idx_t n) {
    return A005153_a(n);
}
