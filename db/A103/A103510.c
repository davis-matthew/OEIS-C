/*
 * A103510  a(n) = 1 + 2 * least i such that A103509(i)=n+1, 0 if no such i
 *          exists.
 * https://oeis.org/A103510
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, hard
 * Formula:   a(n) = 1 + 2*least i with A103509(i) = n+1, i.e. the least odd m
 *            such that the smallest prime p with (m-p)/2 an odd prime is
 *            prime(n+1); found by search
 * Range:     u8 n <= 9, u16 n <= 46, u32 n <= 46, u64 n <= 46, u128 n <= 46,
 *            big any n
 * Validated: partial, pass, 46 terms through n = 46 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stddef.h>
#include "../utils/is_prime_u64.h"

static uint64_t *A103510_pr = NULL;
static size_t A103510_cnt = 0;
static size_t A103510_cap = 0;

static void A103510_fill(size_t need) {
    if (A103510_cap < need) {
        size_t nc = need + 16;
        uint64_t *t = (uint64_t *)realloc(A103510_pr, nc * sizeof(uint64_t));
        if (!t) abort();
        A103510_pr = t;
        A103510_cap = nc;
    }
    uint64_t c = A103510_cnt ? A103510_pr[A103510_cnt - 1] + 2 : 2;
    if (A103510_cnt == 0) { A103510_pr[0] = 2; A103510_cnt = 1; c = 3; }
    while (A103510_cnt < need) {
        bool ok = true;
        for (size_t i = 1; i < A103510_cnt; i++) {
            uint64_t p = A103510_pr[i];
            if (p * p > c) break;
            if (c % p == 0) { ok = false; break; }
        }
        if (ok) A103510_pr[A103510_cnt++] = c;
        c += 2;
    }
}

seq_t a(idx_t n)
{
    size_t j = (size_t)n + 1;
    A103510_fill(j);
    uint64_t target = A103510_pr[j - 1];
    for (uint64_t m = 9; ; m += 2) {
        if (m < target + 6) continue;
        bool earlier = false;
        for (size_t i = 1; i + 1 < j; i++) {
            uint64_t p = A103510_pr[i];
            if (m < p + 6) break;
            uint64_t q = (m - p) >> 1;
            if (q >= 3 && is_prime_u64(q)) { earlier = true; break; }
        }
        if (earlier) continue;
        uint64_t q = (m - target) >> 1;
        if (q >= 3 && is_prime_u64(q)) return (seq_t)m;
    }
}
