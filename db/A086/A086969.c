/*
 * A086969  Duplicate of A014692.
 * https://oeis.org/A086969
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = prime(n) - (n-1)
 * Range:     i8 n <= 25, i16 n <= 25, i32 n <= 25, i64 n <= 25, i128 n <= 25,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 25 (2026-11-21)
 * Helpers:   build_primes
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <stdint.h>
#include <stddef.h>
#include "../utils/build_primes.h"

static size_t A014692_limit_for_idx(idx_t n) {
    if (n < 6) return 15;
    double nn = (double)n;
    double bound = nn * (log(nn) + log(log(nn))) + 3.0;
    return (size_t)bound;
}

static idx_t *A014692_primes = NULL;
static size_t A014692_count = 0;

static void A014692_ensure(idx_t n) {
    if (n <= A014692_count) return;
    idx_t limit = A014692_limit_for_idx(n);
    if (A014692_primes) free(A014692_primes);
    A014692_primes = NULL;
    A014692_count = 0;
    build_primes(limit, &A014692_primes, &A014692_count);
}

static seq_t A014692_a(idx_t n) {
    if (n == 0) return 0;
    A014692_ensure(n);
    idx_t p_n = A014692_primes[n - 1];
    return (seq_t)p_n - (seq_t)(n - 1);
}

seq_t a(idx_t n) {
    return A014692_a(n);
}
