/*
 * A134767  Indices where primes occur in variant of permutational numbers
 *          A134750.
 * https://oeis.org/A134767
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = index m of the n-th prime term in A134750 (search: scan m
 *            = 1, 2, ... and test A134750(m) for primality by trial division)
 * Range:     u8 n <= 6, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t A134750_a(idx_t n) {
    if (n == 1) return (seq_t)1;

    seq_t target = (seq_t)n;
    seq_t cum = 1;
    seq_t fact = 1;

    idx_t k = 1;
    for (idx_t j = 2;; ++j) {
        fact = fact * (seq_t)j;
        if (cum + fact >= target) {
            k = j;
            break;
        }
        cum += fact;
    }

    seq_t r = target - cum - 1;

    seq_t *fact_arr = mem_new(seq_t, (k + 1));
    fact_arr[0] = (seq_t)1;
    for (idx_t i = 1; i <= k; ++i) {
        fact_arr[i] = fact_arr[i - 1] * (seq_t)i;
    }

    idx_t *digits = (idx_t *)malloc(k * sizeof(idx_t));
    for (idx_t i = 0; i < k; ++i) digits[i] = i + 1;

    seq_t value = 0;
    idx_t remaining = k;
    for (idx_t pos = k; pos >= 1; --pos) {
        seq_t f = fact_arr[pos - 1];
        idx_t index = (idx_t)(r / f);
        r = r % f;

        seq_t d = (seq_t)digits[index];
        value = value * (seq_t)k + d;

        if (index + 1 < remaining)
            memmove(&digits[index], &digits[index + 1],
                    (remaining - index - 1) * sizeof(idx_t));
        --remaining;
    }

    free(digits);
    mem_free(fact_arr);
    return value;
}

static bool A134767_isprime(seq_t v) {
    if (v < 2) return false;
    if (v < 4) return true;
    if (v % 2 == 0 || v % 3 == 0) return false;
    for (seq_t d = 5; d * d <= v; d += 6) {
        if (v % d == 0 || v % (d + 2) == 0) return false;
    }
    return true;
}

seq_t a(idx_t n) {
    static idx_t found[4096];
    static idx_t cnt = 0;
    static idx_t next_m = 1;

    while (cnt < n) {
        idx_t m = next_m++;
        if (A134767_isprime(A134750_a(m))) {
            if (cnt < 4096) found[cnt] = m;
            ++cnt;
            if (cnt == n) return (seq_t)m;
        }
    }
    if (n <= 4096) return (seq_t)found[n - 1];

    /* fallback for very large n: rescan */
    idx_t c = 0;
    for (idx_t m = 1;; ++m) {
        if (A134767_isprime(A134750_a(m))) {
            if (++c == n) return (seq_t)m;
        }
    }
}
