/*
 * A292283  Numbers n such that f(g(n)) - g(f(n)) = n where f = A001065 and g
 *          = A051953.
 * https://oeis.org/A292283
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   search over primes p (all known terms are n = 2p): n = 2p is a
 *            term iff sigma(p+1) + phi(p+3) = 4p+4; segmented prime sieve
 *            with pruned trial division, results memoized
 * Range:     u8 none, u16 n <= 1, u32 n <= 4, u64 n <= 4, u128 n <= 4,
 *            big any n
 * Validated: partial, pass, 4 terms through n = 4 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

#define A292283_SEG (1u << 22)

static uint64_t A292283_phi(uint64_t m) {
    uint64_t r = m;
    for (uint64_t d = 2; d * d <= m; d++) {
        if (m % d == 0) {
            while (m % d == 0) m /= d;
            r -= r / d;
        }
    }
    if (m > 1) r -= r / m;
    return r;
}

static bool A292283_test(uint64_t p) {
    uint64_t m = p + 1, r = m, s = 1;
    uint64_t need = 3 * m - 1;
    uint64_t d;
    for (d = 2; d <= 100; d++) {
        if (r % d == 0) {
            uint64_t term = 1, pw = 1;
            while (r % d == 0) { r /= d; pw *= d; term += pw; }
            s *= term;
        }
    }
    if (r > 1) {
        if ((unsigned __int128)s * r * 105 < (unsigned __int128)need * 100) return false;
    } else {
        if (s < need) return false;
    }
    for (d = 101; d * d <= r; d++) {
        if (r % d == 0) {
            uint64_t term = 1, pw = 1;
            while (r % d == 0) { r /= d; pw *= d; term += pw; }
            s *= term;
        }
    }
    if (r > 1) s *= (r + 1);
    if (s < need) return false;
    return s + A292283_phi(p + 3) == 4 * p + 4;
}

static uint32_t *A292283_bp = 0;
static size_t A292283_nbp = 0;
static uint64_t A292283_next_lo = 3;
static uint64_t A292283_terms[256];
static size_t A292283_cnt = 0;

static void A292283_init(void) {
    if (A292283_bp) return;
    const uint32_t L = 1u << 20;
    unsigned char *c = (unsigned char *)calloc(L + 1, 1);
    A292283_bp = (uint32_t *)malloc(sizeof(uint32_t) * 90000);
    for (uint32_t i = 2; i <= L; i++) {
        if (!c[i]) {
            if (i > 2) A292283_bp[A292283_nbp++] = i;
            for (uint64_t j = (uint64_t)i * i; j <= L; j += i) c[j] = 1;
        }
    }
    free(c);
}

seq_t a(idx_t n) {
    A292283_init();
    unsigned char *seg = 0;
    while (A292283_cnt < n && A292283_cnt < 256) {
        if (!seg) seg = (unsigned char *)malloc(A292283_SEG);
        uint64_t lo = A292283_next_lo;
        uint64_t hi = lo + 2ull * A292283_SEG;
        for (uint32_t i = 0; i < A292283_SEG; i++) seg[i] = 0;
        for (size_t k = 0; k < A292283_nbp; k++) {
            uint64_t q = A292283_bp[k];
            if (q * q >= hi) break;
            uint64_t st = q * q;
            if (st < lo) {
                st = ((lo + q - 1) / q) * q;
                if ((st & 1) == 0) st += q;
            }
            for (uint64_t j = (st - lo) / 2; j < A292283_SEG; j += q) seg[j] = 1;
        }
        for (uint32_t i = 0; i < A292283_SEG && A292283_cnt < 256; i++) {
            if (!seg[i]) {
                uint64_t p = lo + 2ull * i;
                if (p > 1 && A292283_test(p)) A292283_terms[A292283_cnt++] = 2 * p;
            }
        }
        A292283_next_lo = hi;
    }
    if (seg) free(seg);
    return (seq_t)A292283_terms[n - 1];
}
