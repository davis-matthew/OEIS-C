/*
 * A343225  Primitive terms of A343218. Numbers k such that A343220(k) = 1.
 * https://oeis.org/A343225
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k such that A343220(k) = 1, where A343220(k) counts
 *            unitary divisors d of k with A003415(sigma(d)) > d; found by
 *            direct search
 * Range:     u8 n <= 20, u16 n <= 71, u32 n <= 71, u64 n <= 71, u128 n <= 71,
 *            big any n
 * Validated: partial, pass, 71 terms through n = 71 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static seq_t A343225_deriv(seq_t m) {
    if (m <= 1) return 0;
    seq_t result = 0;
    seq_t rem = m;
    for (seq_t p = 2; p * p <= rem; p++) {
        int e = 0;
        while (rem % p == 0) { e++; rem /= p; }
        if (e > 0) result += (m / p) * (seq_t)e;
    }
    if (rem > 1) result += m / rem;
    return result;
}

static bool A343225_is_one(seq_t n) {
    seq_t pp[64];
    seq_t sg[64];
    int k = 0;
    seq_t rem = n;
    for (seq_t p = 2; p * p <= rem; p++) {
        if (rem % p == 0) {
            seq_t pw = 1, s = 1;
            while (rem % p == 0) {
                rem /= p;
                pw *= p;
                s += pw;
            }
            pp[k] = pw; sg[k] = s; k++;
        }
    }
    if (rem > 1) {
        pp[k] = rem; sg[k] = rem + 1; k++;
    }
    int count = 0;
    idx_t total = ((idx_t)1) << k;
    for (idx_t mask = 0; mask < total; mask++) {
        seq_t d = 1, s = 1;
        for (int i = 0; i < k; i++) {
            if ((mask >> i) & 1) {
                d *= pp[i];
                s *= sg[i];
            }
        }
        if (A343225_deriv(s) > d) {
            count++;
            if (count > 1) return false;
        }
    }
    return count == 1;
}

seq_t a(idx_t n) {
    idx_t count = 0;
    seq_t k = 0;
    while (count < n) {
        k++;
        if (A343225_is_one(k)) count++;
    }
    return k;
}
