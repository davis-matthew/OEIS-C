/*
 * A145019  A002330(n)*A002331(n).
 * https://oeis.org/A145019
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A002330(n+1)*A002331(n+1), where for the (n+1)-th prime p
 *            in {2} U {p == 1 mod 4}, p = x^2 + y^2 with x <= y; a(n) = x*y.
 *            Computed by search
 * Range:     u8 n <= 47, u16 n <= 63, u32 n <= 63, u64 n <= 63, u128 n <= 63,
 *            big any n
 * Validated: partial, pass, 64 terms through n = 63 (2026-11-21)
 * Helpers:   is_prime_u64, isqrt_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/is_prime_u64.h"
#include "../utils/isqrt_u64.h"

static uint64_t *a145019_pr = NULL;
static size_t a145019_cnt = 0, a145019_cap = 0;

static void a145019_ensure(size_t need) {
    if (a145019_cnt == 0) {
        a145019_cap = 1024;
        a145019_pr = (uint64_t *)malloc(a145019_cap * sizeof(uint64_t));
        a145019_pr[0] = 2;
        a145019_cnt = 1;
    }
    uint64_t p = a145019_pr[a145019_cnt - 1];
    if (p < 5) p = 1;
    while (a145019_cnt < need) {
        p += 4;
        if (is_prime_u64(p)) {
            if (a145019_cnt == a145019_cap) {
                a145019_cap *= 2;
                a145019_pr = (uint64_t *)realloc(a145019_pr, a145019_cap * sizeof(uint64_t));
            }
            a145019_pr[a145019_cnt++] = p;
        }
    }
}

seq_t a(idx_t n) {
    a145019_ensure((size_t)n + 1);
    uint64_t p = a145019_pr[n];
    uint64_t y = isqrt_u64(p);
    uint64_t x = 1;
    while (x <= y) {
        uint64_t s = x * x + y * y;
        if (s == p) return (seq_t)x * (seq_t)y;
        if (s < p) x++;
        else y--;
    }
    return (seq_t)0;
}
