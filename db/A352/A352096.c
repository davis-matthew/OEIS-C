/*
 * A352096  Fixed points in A097465.
 * https://oeis.org/A352096
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   search -- simulate A097465 greedily (a(1)=1; next term is the
 *            smallest unused positive integer coprime to the previous one and
 *            not equal to it +- 1) in native 64-bit arithmetic, and collect
 *            the indices k with A097465(k) = k
 * Range:     u8 n <= 5, u16 n <= 19, u32 n <= 39, u64 n <= 39, u128 n <= 39,
 *            big any n
 * Validated: partial, pass, 39 terms through n = 39 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>
#include "../utils/mem.h"

static uint64_t A352096_gcd(uint64_t x, uint64_t y) {
    while (y) { uint64_t t = x % y; x = y; y = t; }
    return x;
}

static uint64_t *A352096_bits = NULL;
static uint64_t A352096_nbits = 0;

static void A352096_ensure(uint64_t idx) {
    if (idx < A352096_nbits) return;
    uint64_t nb = A352096_nbits ? A352096_nbits : ((uint64_t)1 << 20);
    while (idx >= nb) nb *= 2;
    size_t oldw = (size_t)(A352096_nbits / 64), neww = (size_t)(nb / 64);
    uint64_t *t = (uint64_t*)realloc(A352096_bits, neww * sizeof(uint64_t));
    memset(t + oldw, 0, (neww - oldw) * sizeof(uint64_t));
    A352096_bits = t;
    A352096_nbits = nb;
}

static bool A352096_used(uint64_t x) {
    if (x >= A352096_nbits) return false;
    return (A352096_bits[x >> 6] >> (x & 63)) & 1;
}

static void A352096_mark(uint64_t x) {
    A352096_ensure(x);
    A352096_bits[x >> 6] |= (uint64_t)1 << (x & 63);
}

seq_t a(idx_t n) {
    static uint64_t *found = NULL;
    static size_t fcnt = 0, fcap = 0;
    static uint64_t last = 1, minun = 2, k = 1;

    if (found == NULL) {
        fcap = 64;
        found = (uint64_t*)malloc(fcap * sizeof(uint64_t));
        A352096_ensure(1);
        A352096_mark(1);
        found[0] = 1;
        fcnt = 1;
        last = 1; minun = 2; k = 1;
    }

    while (fcnt < (size_t)n) {
        ++k;
        uint64_t cand = minun;
        for (;;) {
            if (!A352096_used(cand) && cand != last + 1 && cand != last - 1 &&
                !(((cand | last) & 1) == 0) &&
                A352096_gcd(cand, last) == 1)
                break;
            ++cand;
        }
        A352096_mark(cand);
        while (A352096_used(minun)) ++minun;
        last = cand;
        if (cand == k) {
            if (fcnt >= fcap) {
                fcap *= 2;
                found = (uint64_t*)realloc(found, fcap * sizeof(uint64_t));
            }
            found[fcnt++] = k;
        }
    }
    return (seq_t)found[n - 1];
}
