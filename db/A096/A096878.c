/*
 * A096878  Primes arising in A096134 (as absolute first differences).
 * https://oeis.org/A096878
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search. b(1) = 2; b(m) is the smallest positive multiple of m
 *            such that |b(m) - b(m-1)| is a prime not used before as a
 *            difference, and gcd(b(m), m+1) = 1 (so the sequence can always
 *            continue). This b is A096134, and a(n) = |A096134(n) -
 *            A096134(n+1)|
 * Range:     u8 n <= 21, u16 n <= 59, u32 n <= 59, u64 n <= 59, u128 n <= 59,
 *            big any n
 * Validated: partial, pass, 59 terms through n = 59 (2026-11-21)
 * Helpers:   gcd_u64, is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/is_prime_u64.h"
#include "../utils/gcd_u64.h"

static uint64_t *bseq = NULL;   /* bseq[1..blen] */
static size_t blen = 0, bcap = 0;
static uint64_t *usedp = NULL;  /* differences used so far */
static size_t ucnt = 0, ucap = 0;

static bool prime_used(uint64_t p)
{
    size_t i;
    for (i = 0; i < ucnt; i++)
        if (usedp[i] == p) return true;
    return false;
}

static void push_used(uint64_t p)
{
    if (ucnt == ucap) {
        ucap = ucap ? ucap * 2 : 64;
        usedp = (uint64_t *)realloc(usedp, ucap * sizeof(uint64_t));
    }
    usedp[ucnt++] = p;
}

static void extend_to(size_t m)
{
    if (bseq == NULL) {
        bcap = 64;
        bseq = (uint64_t *)malloc(bcap * sizeof(uint64_t));
        bseq[0] = 0;
        bseq[1] = 2;
        blen = 1;
    }
    while (blen < m) {
        size_t idx = blen + 1;
        uint64_t prev = bseq[blen];
        uint64_t k, x = 0, d = 0;
        for (k = 1;; k++) {
            x = (uint64_t)idx * k;
            d = x > prev ? x - prev : prev - x;
            if (d < 2) continue;
            if (!is_prime_u64(d)) continue;
            if (prime_used(d)) continue;
            if (gcd_u64(x, (uint64_t)idx + 1) != 1) continue;
            break;
        }
        push_used(d);
        if (idx + 1 > bcap) {
            bcap *= 2;
            bseq = (uint64_t *)realloc(bseq, bcap * sizeof(uint64_t));
        }
        bseq[idx] = x;
        blen = idx;
    }
}

seq_t a(idx_t n)
{
    uint64_t u, v;
    extend_to((size_t)n + 1);
    u = bseq[n];
    v = bseq[n + 1];
    return (seq_t)(u > v ? u - v : v - u);
}
