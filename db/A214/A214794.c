/*
 * A214794  Numbers n such that n-5=A214793(n).
 * https://oeis.org/A214794
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th number m>=7 with m-5 = A214793(m), i.e. m |
 *            Fibonacci(m-6)+13 and no smaller j in 1..m-6 has m |
 *            Fibonacci(j)+13; found by increasing search
 * Range:     u8 n <= 16, u16 n <= 42, u32 n <= 42, u64 n <= 42, u128 n <= 42,
 *            big any n
 * Validated: partial, pass, 42 terms through n = 42 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t A214794_fibmod(uint64_t k, uint64_t m) {
    uint64_t a = 0, b = 1 % m; /* F(0), F(1) */
    int top = 63;
    while (top >= 0 && !((k >> top) & 1)) top--;
    for (int i = top; i >= 0; i--) {
        uint64_t t = (2 * b + m - a) % m;
        uint64_t c = (a * t) % m;
        uint64_t d = (a * a + b * b) % m;
        if ((k >> i) & 1) { a = d; b = (c + d) % m; }
        else { a = c; b = d; }
    }
    return a;
}

static bool A214794_ok(uint64_t m) {
    uint64_t j = m - 6;
    if ((A214794_fibmod(j, m) + 13) % m != 0) return false;
    uint64_t fp = 0, fc = 1 % m;
    for (uint64_t i = 1; i < j; i++) {
        if ((fc + 13) % m == 0) return false;
        uint64_t fn = (fp + fc) % m;
        fp = fc; fc = fn;
    }
    return true;
}

static uint64_t *A214794_terms = NULL;
static size_t A214794_cnt = 0, A214794_cap = 0;
static uint64_t A214794_next = 7;

seq_t a(idx_t n) {
    if (n == 0) return 0;
    while (A214794_cnt < (size_t)n) {
        uint64_t m = A214794_next++;
        if (A214794_ok(m)) {
            if (A214794_cnt == A214794_cap) {
                A214794_cap = A214794_cap ? A214794_cap * 2 : 64;
                A214794_terms = (uint64_t *)realloc(A214794_terms, A214794_cap * sizeof(uint64_t));
            }
            A214794_terms[A214794_cnt++] = m;
        }
    }
    return (seq_t)A214794_terms[n - 1];
}
