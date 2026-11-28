/*
 * A161118  Honaker emirps: terms in A033548 that are emirps.
 * https://oeis.org/A161118
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th prime p with digitsum(p) = digitsum(pi(p)) (A033548)
 *            such that reverse(p) is a different prime (A006567); computed by
 *            a growing sieve and scan
 * Range:     u8 none, u16 n <= 35, u32 n <= 35, u64 n <= 35, u128 n <= 35,
 *            big any n
 * Validated: partial, pass, 35 terms through n = 35 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/is_prime_u64.h"

static uint64_t *A161118_list = NULL;
static uint64_t A161118_cnt = 0;
static uint64_t A161118_limit = 0;

static uint64_t A161118_ds(uint64_t x) {
    uint64_t s = 0;
    while (x) { s += x % 10; x /= 10; }
    return s;
}

static uint64_t A161118_rev(uint64_t x) {
    uint64_t r = 0;
    while (x) { r = r * 10 + x % 10; x /= 10; }
    return r;
}

static void A161118_build(uint64_t limit) {
    uint8_t *sv = (uint8_t *)malloc((size_t)limit + 1);
    uint64_t cap = 64, cnt = 0, idx = 0;
    uint64_t *lst;
    if (!sv) exit(1);
    lst = (uint64_t *)malloc(cap * sizeof(uint64_t));
    if (!lst) exit(1);
    for (uint64_t i = 0; i <= limit; i++) sv[i] = 1;
    sv[0] = 0; if (limit >= 1) sv[1] = 0;
    for (uint64_t p = 2; p * p <= limit; p++)
        if (sv[p])
            for (uint64_t m = p * p; m <= limit; m += p) sv[m] = 0;
    for (uint64_t p = 2; p <= limit; p++) {
        if (!sv[p]) continue;
        idx++;
        if (A161118_ds(p) != A161118_ds(idx)) continue;
        uint64_t r = A161118_rev(p);
        if (r == p || !is_prime_u64(r)) continue;
        if (cnt == cap) {
            cap *= 2;
            lst = (uint64_t *)realloc(lst, cap * sizeof(uint64_t));
            if (!lst) exit(1);
        }
        lst[cnt++] = p;
    }
    free(sv);
    free(A161118_list);
    A161118_list = lst;
    A161118_cnt = cnt;
    A161118_limit = limit;
}

seq_t a(idx_t n) {
    if (A161118_limit == 0) A161118_build((uint64_t)1 << 20);
    while ((uint64_t)n > A161118_cnt)
        A161118_build(A161118_limit * 4);
    return (seq_t)A161118_list[(size_t)(n - 1)];
}
