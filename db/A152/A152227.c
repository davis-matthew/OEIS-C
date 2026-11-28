/*
 * A152227  Eigentriangle, row sums = A002426.
 * https://oeis.org/A152227
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(r,c) = A007971(r-c+1) * A002426(c-1), 1 <= c <= r; n =
 *            r(r-1)/2 + c (M*Q, M has A007971 in every column, Q diagonal
 *            A002426)
 * Range:     u8 n <= 34, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t A002426_a(idx_t n) {
    seq_t p2 = 1, p1 = 1;
    idx_t i;
    if (n <= 1) return 1;
    for (i = 2; i <= n; i++) {
        seq_t N = (seq_t)i;
        seq_t q1, r1, q2, r2, c1, c2, cur;
        if (N == 0) break;
        q1 = p1 / N; r1 = p1 % N;
        q2 = p2 / N; r2 = p2 % N;
        c1 = N * 2 - 1;
        c2 = (N - 1) * 3;
        cur = c1 * q1 + c2 * q2 + (c1 * r1 + c2 * r2) / N;
        p2 = p1;
        p1 = cur;
    }
    return p1;
}

static bool A007971_is_fixed_width(void)
{
    seq_t t = 1;
    int i;
    for (i = 0; i < 256; i++) {
        t *= 2;
        if (t == 0)
            return true;
    }
    return false;
}

static seq_t *A007971_cache = NULL;
static idx_t A007971_cache_len = 0;
static idx_t A007971_max_computed = 0;

static seq_t A007971_a(idx_t n) {
    if (n == 0) return 0;
    if (n == 1) return 1;
    if (n == 2) return 2;

    if (A007971_cache == NULL) {
        A007971_cache_len = 128;
        A007971_cache = mem_new(seq_t, A007971_cache_len);
        A007971_cache[0] = 0;
        A007971_cache[1] = 1;
        A007971_cache[2] = 2;
        A007971_max_computed = 2;
    }

    if (n >= A007971_cache_len) {
        idx_t new_len = A007971_cache_len;
        while (n >= new_len) new_len *= 2;
        seq_t *new_cache = mem_new(seq_t, new_len);
        for (idx_t i = 0; i <= A007971_max_computed; i++) new_cache[i] = A007971_cache[i];
        mem_free(A007971_cache);
        A007971_cache = new_cache;
        A007971_cache_len = new_len;
    }

    bool fixed = A007971_is_fixed_width();
    for (idx_t j = A007971_max_computed + 1; j <= n; j++) {
        if (fixed) {
            seq_t sum = 0;
            for (idx_t i = 1; 2 * i < j; i++) {
                sum += A007971_cache[i] * A007971_cache[j - i];
            }
            if (j % 2 == 0) {
                seq_t h = A007971_cache[j / 2];
                sum += (h / 2) * h;
            }
            A007971_cache[j] = sum;
        } else {
            seq_t t = (seq_t)(2 * j - 3) * A007971_cache[j - 1]
                    + (seq_t)(3 * j - 9) * A007971_cache[j - 2];
            A007971_cache[j] = t / (seq_t)j;
        }
    }

    if (n > A007971_max_computed) A007971_max_computed = n;

    return A007971_cache[n];
}

seq_t a(idx_t n) {
    idx_t r = 1;
    while (r * (r + 1) / 2 < n) r++;
    idx_t c = n - r * (r - 1) / 2;
    return A007971_a(r - c + 1) * A002426_a(c - 1);
}
