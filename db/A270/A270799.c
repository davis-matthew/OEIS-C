/*
 * A270799  Artiads (A001583) congruent to 1 mod 50 and having 2 as a quintic
 *          residue.
 * https://oeis.org/A270799
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search -- a(n) is the n-th prime p == 1 (mod 50) with
 *            2^((p-1)/5) == 1 (mod p) and p dividing Fibonacci((p-1)/5)
 *            (A001583 membership)
 * Range:     u8 none, u16 n <= 19, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   is_prime_u64, mulmod
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "../utils/mulmod.h"
#include "../utils/is_prime_u64.h"

static uint64_t a270799_fib(uint64_t k, uint64_t m) {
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

static uint64_t a270799_pow2(uint64_t e, uint64_t m) {
    uint64_t r = 1, b = 2 % m;
    while (e) {
        if (e & 1) r = mulmod(r, b, m);
        b = mulmod(b, b, m);
        e >>= 1;
    }
    return r;
}

static uint64_t *a270799_terms = NULL;
static uint64_t a270799_cnt = 0;
static uint64_t a270799_cap = 0;
static uint64_t a270799_next = 51; /* next candidate p == 1 mod 50 */

seq_t a(idx_t n) {
    if (n < 1) return (seq_t)0;
    while (a270799_cnt < n) {
        uint64_t p = a270799_next;
        a270799_next += 50;
        uint64_t k = (p - 1) / 5;
        if (a270799_pow2(k, p) != 1) continue;
        if (!is_prime_u64(p)) continue;
        if (a270799_fib(k, p) != 0) continue;
        if (a270799_cnt == a270799_cap) {
            a270799_cap = a270799_cap ? a270799_cap * 2 : 64;
            a270799_terms = (uint64_t *)realloc(a270799_terms, (size_t)a270799_cap * sizeof(uint64_t));
        }
        a270799_terms[a270799_cnt++] = p;
    }
    return (seq_t)a270799_terms[n - 1];
}
