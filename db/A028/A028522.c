/*
 * A028522  Duplicate of A007246.
 * https://oeis.org/A028522
 *
 * Offset:    -1    (a(-1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = |A007246(n)| = coefficient of q^n in chi(q)^24/q - 24,
 *            where chi(q) = prod_{k>=0} (1 + q^(2k+1)); a(-1) = 1, a(0) = 0
 * Range:     i8 n <= 0, i16 n <= 3, i32 n <= 5, i64 n <= 5, i128 n <= 5,
 *            big any n
 * Validated: partial, pass, 7 terms through n = 5 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    if (n < -1) return 0;
    if (n == 0) return 0;

    idx_t degree = n + 1;

    /* chi(q) = prod (1 + q^(2k+1)), truncated at degree */
    seq_t *chi = mem_new(seq_t, degree + 1);
    chi[0] = 1;
    for (idx_t ex = 1; ex <= degree; ex += 2) {
        for (idx_t i = degree; i >= ex; i--) {
            chi[i] += chi[i - ex];
        }
    }

    seq_t *result = mem_new(seq_t, degree + 1);
    result[0] = 1;
    seq_t *base = mem_new(seq_t, degree + 1);
    for (idx_t i = 0; i <= degree; i++) base[i] = chi[i];

    for (int pw = 24; pw > 0; pw >>= 1) {
        if (pw & 1) {
            seq_t *temp = mem_new(seq_t, degree + 1);
            for (idx_t i = 0; i <= degree; i++) {
                if (result[i] == 0) continue;
                for (idx_t j = 0; i + j <= degree; j++) {
                    temp[i + j] += result[i] * base[j];
                }
            }
            mem_free(result);
            result = temp;
        }
        if (pw > 1) {
            seq_t *temp = mem_new(seq_t, degree + 1);
            for (idx_t i = 0; i <= degree; i++) {
                if (base[i] == 0) continue;
                for (idx_t j = 0; i + j <= degree; j++) {
                    temp[i + j] += base[i] * base[j];
                }
            }
            mem_free(base);
            base = temp;
        }
    }

    seq_t coeff = result[degree];

    mem_free(chi);
    mem_free(result);
    mem_free(base);

    return coeff;
}
