/*
 * A121095  Duplicate of A000908.
 * https://oeis.org/A121095
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = A000908(n) (duplicate); a(n) = (T(n) - 3*u(n/2) -
 *            3*u((n+1)/2) + 3*u((n-3)/6) - u(n/3))/6 for n > 0, with T(n) =
 *            3*binomial(2n+3,n)/(2n+3), u(m) = Catalan(m) if m is an integer
 *            else 0; a(0) = 0
 * Range:     i8 n <= 5, i16 n <= 10, i32 n <= 18, i64 n <= 26, i128 n <= 26,
 *            big any n
 * Validated: partial, pass, 27 terms through n = 26 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static void A000908_add(uint32_t *a, const uint32_t *b, size_t L) {
    uint64_t c = 0;
    size_t i;
    for (i = 0; i < L; i++) {
        uint64_t t = (uint64_t)a[i] + b[i] + c;
        a[i] = (uint32_t)t;
        c = t >> 32;
    }
}

static void A000908_div(uint32_t *x, size_t L, uint32_t d) {
    uint64_t r = 0;
    size_t i = L;
    while (i > 0) {
        i--;
        uint64_t t = (r << 32) | x[i];
        x[i] = (uint32_t)(t / d);
        r = t % d;
    }
}

static void A000908_mul(uint32_t *x, size_t L, uint32_t m) {
    uint64_t c = 0;
    size_t i;
    for (i = 0; i < L; i++) {
        uint64_t t = (uint64_t)x[i] * m + c;
        x[i] = (uint32_t)t;
        c = t >> 32;
    }
}

static void A000908_set1(uint32_t *x, size_t L) {
    memset(x, 0, L * sizeof(uint32_t));
    x[0] = 1;
}

static void A000908_cat(uint32_t *x, size_t L, uint64_t k) {
    uint64_t i;
    A000908_set1(x, L);
    for (i = 0; i < k; i++) {
        A000908_mul(x, L, (uint32_t)(2 * (2 * i + 1)));
        A000908_div(x, L, (uint32_t)(i + 2));
    }
}

static void A000908_sub(uint32_t *a, const uint32_t *b, size_t L) {
    uint64_t br = 0;
    size_t i;
    for (i = 0; i < L; i++) {
        uint64_t t = (uint64_t)a[i] - (uint64_t)b[i] - br;
        a[i] = (uint32_t)t;
        br = (t >> 63) & 1u;
    }
}

static seq_t A000908_a(idx_t n) {
    if (n == 0) return 0;
    size_t L = (size_t)((2 * n + 3) / 32 + 4);
    uint32_t *acc = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint32_t *tmp = (uint32_t *)calloc(L, sizeof(uint32_t));
    idx_t i;

    A000908_set1(acc, L);
    for (i = 1; i <= n; i++) {
        A000908_mul(acc, L, (uint32_t)(n + 3 + i));
        A000908_div(acc, L, (uint32_t)i);
    }
    A000908_mul(acc, L, 3u);
    A000908_div(acc, L, (uint32_t)(2 * n + 3));

    if (n % 6 == 3) {
        A000908_cat(tmp, L, (n - 3) / 6);
        A000908_mul(tmp, L, 3u);
        A000908_add(acc, tmp, L);
    }
    if (n % 2 == 0) A000908_cat(tmp, L, n / 2);
    else A000908_cat(tmp, L, (n + 1) / 2);
    A000908_mul(tmp, L, 3u);
    A000908_sub(acc, tmp, L);
    if (n % 3 == 0) {
        A000908_cat(tmp, L, n / 3);
        A000908_sub(acc, tmp, L);
    }

    A000908_div(acc, L, 6u);

    size_t top = L;
    while (top > 0 && acc[top - 1] == 0) top--;
    seq_t res = 0;
    while (top > 0) {
        top--;
        int k;
        for (k = 0; k < 4; k++) res = (seq_t)(res * 256u);
        res += (seq_t)acc[top];
    }
    free(acc);
    free(tmp);
    return res;
}

seq_t a(idx_t n) {
    return A000908_a(n);
}
