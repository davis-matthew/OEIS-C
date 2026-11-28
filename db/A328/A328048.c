/*
 * A328048  a(n) = A001222(A328047(n)).
 * https://oeis.org/A328048
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A001222(A328047(n)), where A328047 is the greedy
 *            permutation with a(1)=1 and a(n) = smallest unused positive
 *            integer m with bigomega(m) != bigomega(a(n-1)); computed by
 *            direct greedy search
 * Range:     u8 n <= 87, u16 n <= 87, u32 n <= 87, u64 n <= 87, u128 n <= 87,
 *            big any n
 * Validated: partial, pass, 87 terms through n = 87 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

static unsigned A328048_omega(uint64_t m) {
    unsigned c = 0;
    while ((m & 1) == 0) { m >>= 1; c++; }
    for (uint64_t p = 3; p <= m / p; p += 2) {
        while (m % p == 0) { m /= p; c++; }
    }
    if (m > 1) c++;
    return c;
}

static unsigned char *A328048_used = NULL;
static size_t A328048_used_cap = 0;
static unsigned char *A328048_res = NULL;
static size_t A328048_len = 0;
static size_t A328048_cap = 0;
static uint64_t A328048_lo = 1;

static void A328048_ensure_used(size_t need) {
    if (need < A328048_used_cap) return;
    size_t nc = A328048_used_cap ? A328048_used_cap * 2 : 1024;
    while (nc <= need) nc *= 2;
    A328048_used = (unsigned char *)realloc(A328048_used, nc);
    memset(A328048_used + A328048_used_cap, 0, nc - A328048_used_cap);
    A328048_used_cap = nc;
}

static void A328048_push(uint64_t v, unsigned om) {
    if (A328048_len >= A328048_cap) {
        size_t nc = A328048_cap ? A328048_cap * 2 : 256;
        A328048_res = (unsigned char *)realloc(A328048_res, nc);
        A328048_cap = nc;
    }
    A328048_res[A328048_len++] = (unsigned char)om;
    A328048_ensure_used((size_t)v + 1);
    A328048_used[v] = 1;
}

seq_t a(idx_t n) {
    if (n == 0) return 0;
    if (A328048_len == 0) {
        A328048_push(1, 0);
    }
    while (A328048_len < (size_t)n) {
        unsigned last = A328048_res[A328048_len - 1];
        while (true) {
            A328048_ensure_used((size_t)A328048_lo + 1);
            if (!A328048_used[A328048_lo]) break;
            A328048_lo++;
        }
        uint64_t c = A328048_lo;
        for (;; c++) {
            A328048_ensure_used((size_t)c + 1);
            if (A328048_used[c]) continue;
            unsigned om = A328048_omega(c);
            if (om != last) {
                A328048_push(c, om);
                break;
            }
        }
    }
    return (seq_t)A328048_res[(size_t)n - 1];
}
