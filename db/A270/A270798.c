/*
 * A270798  Hyperartiads.
 * https://oeis.org/A270798
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   search/sieve -- primes p == 1 (mod 5) with Fibonacci((p-1)/5) ==
 *            0 (mod p) (A001583) and 5^((p-1)/5) == 1 (mod p)
 * Range:     u8 none, u16 n <= 61, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   mulmod
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "../utils/mulmod.h"

static uint64_t a270798_fib(uint64_t k, uint64_t m) {
    uint64_t f = 0, g = 1;
    int bit = 63;
    while (bit >= 0 && !((k >> bit) & 1)) bit--;
    for (; bit >= 0; bit--) {
        uint64_t t = (2 * g % m + m - f) % m;
        uint64_t c = mulmod(f, t, m);
        uint64_t d = (mulmod(f, f, m) + mulmod(g, g, m)) % m;
        if ((k >> bit) & 1) {
            f = d;
            g = (c + d) % m;
        } else {
            f = c;
            g = d;
        }
    }
    return f;
}

static uint64_t a270798_pow(uint64_t b, uint64_t e, uint64_t m) {
    uint64_t r = 1 % m;
    b %= m;
    while (e) {
        if (e & 1) r = mulmod(r, b, m);
        b = mulmod(b, b, m);
        e >>= 1;
    }
    return r;
}

static uint64_t *a270798_terms = NULL;
static idx_t a270798_cnt = 0;
static uint64_t a270798_limit = 0;

static void a270798_extend(uint64_t limit) {
    unsigned char *comp = (unsigned char *)malloc((size_t)(limit + 1));
    uint64_t i, j, cap;
    idx_t cnt = 0;
    uint64_t *t;
    memset(comp, 0, (size_t)(limit + 1));
    for (i = 2; i * i <= limit; i++)
        if (!comp[i])
            for (j = i * i; j <= limit; j += i) comp[j] = 1;
    cap = 16;
    t = (uint64_t *)malloc((size_t)cap * sizeof(uint64_t));
    for (i = 11; i <= limit; i += 10) {
        if (comp[i]) continue;
        if (a270798_pow(5, (i - 1) / 5, i) != 1) continue;
        if (a270798_fib((i - 1) / 5, i) == 0) {
            if (cnt == cap) {
                cap *= 2;
                t = (uint64_t *)realloc(t, (size_t)cap * sizeof(uint64_t));
            }
            t[cnt++] = i;
        }
    }
    free(comp);
    free(a270798_terms);
    a270798_terms = t;
    a270798_cnt = cnt;
    a270798_limit = limit;
}

seq_t a(idx_t n) {
    if (n < 1) return (seq_t)0;
    while (a270798_cnt < n) {
        uint64_t lim = a270798_limit ? a270798_limit * 2 : 100000;
        a270798_extend(lim);
    }
    return (seq_t)a270798_terms[n - 1];
}
