/*
 * A396685  Numbers k such that 2*k is not the range of A002322, the reduced
 *          totient function.
 * https://oeis.org/A396685
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search. a(n) = n-th k >= 1 such that 2*k is not a value of
 *            A002322 (not in A002174); membership of v in A002174 tested by v
 *            = lcm of lambda(p^e) over those prime powers whose lambda
 *            divides v
 * Range:     u8 n <= 80, u16 n <= 10001, u32 n <= 10001, u64 n <= 10001,
 *            u128 n <= 10001, big any n
 * Validated: full, pass, 10001 terms through n = 10001 (2026-11-26)
 * Helpers:   gcd_u64, is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/gcd_u64.h"
#include "../utils/is_prime_u64.h"

static uint64_t A002174_contrib(uint64_t v, uint64_t d) {
    uint64_t p = d + 1;
    if (!is_prime_u64(p)) return 1;
    if (p == 2) {
        uint64_t c = 1, w = v;
        while (w % 2 == 0) { c *= 2; w /= 2; }
        return c;
    }
    uint64_t c = d;
    while ((v / c) % p == 0) c *= p;
    return c;
}

static bool A002174_ok(uint64_t v) {
    if (v == 1) return true;
    if (v & 1) return false;
    uint64_t L = 1;
    for (uint64_t d = 1; d * d <= v; d++) {
        if (v % d) continue;
        uint64_t e = v / d;
        uint64_t c = A002174_contrib(v, d);
        L = L / gcd_u64(L, c) * c;
        if (e != d) {
            c = A002174_contrib(v, e);
            L = L / gcd_u64(L, c) * c;
        }
        if (L == v) return true;
    }
    return L == v;
}

static uint64_t *A396685_terms = NULL;
static idx_t A396685_cnt = 0, A396685_cap = 0;
static uint64_t A396685_next = 1;

seq_t a(idx_t n) {
    while (A396685_cnt < n) {
        if (!A002174_ok(2 * A396685_next)) {
            if (A396685_cnt == A396685_cap) {
                idx_t nc = A396685_cap ? A396685_cap * 2 : 1024;
                A396685_terms = (uint64_t *)realloc(A396685_terms, sizeof(uint64_t) * nc);
                A396685_cap = nc;
            }
            A396685_terms[A396685_cnt++] = A396685_next;
        }
        A396685_next++;
    }
    return (seq_t)A396685_terms[n - 1];
}
