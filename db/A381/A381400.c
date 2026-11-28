/*
 * A381400  Numbers k >= 2 such that A115588(k) != A381399(k).
 * https://oeis.org/A381400
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = n-th k >= 2 with A115588(k) != A381399(k); found by a
 *            search over k, cached in static state
 * Range:     u8 n <= 2, u16 n <= 836, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

static bool A381400_isp(uint64_t x)
{
    if (x < 2) return false;
    for (uint64_t d = 2; d * d <= x; ++d)
        if (x % d == 0) return false;
    return true;
}

static void A381400_add(uint64_t v, uint64_t *seen, int *cnt)
{
    for (int j = 0; j < *cnt; ++j) if (seen[j] == v) return;
    seen[(*cnt)++] = v;
}

/* collect distinct primes in recursive factorization (A115588) */
static void A381400_collect(uint64_t v, uint64_t *seen, int *cnt)
{
    if (v <= 1) return;
    for (uint64_t p = 2; p * p <= v; ++p) {
        if (v % p == 0) {
            uint64_t e = 0;
            while (v % p == 0) { v /= p; ++e; }
            A381400_add(p, seen, cnt);
            if (e > 1) A381400_collect(e, seen, cnt);
        }
    }
    if (v > 1) A381400_add(v, seen, cnt);
}

static bool A381400_differs(uint64_t k)
{
    uint64_t seen[128];
    int cnt = 0;
    A381400_collect(k, seen, &cnt);

    /* A381399: distinct prime values among bases and exponents */
    uint64_t vals[64];
    int vc = 0;
    uint64_t v = k;
    for (uint64_t p = 2; p * p <= v; ++p) {
        if (v % p == 0) {
            uint64_t e = 0;
            while (v % p == 0) { v /= p; ++e; }
            A381400_add(p, vals, &vc);
            A381400_add(e, vals, &vc);
        }
    }
    if (v > 1) { A381400_add(v, vals, &vc); A381400_add(1, vals, &vc); }
    int c2 = 0;
    for (int i = 0; i < vc; ++i) if (A381400_isp(vals[i])) ++c2;
    return cnt != c2;
}

seq_t a(idx_t n)
{
    static uint64_t *terms = 0;
    static size_t count = 0, cap = 0;
    static uint64_t next_k = 2;
    while (count < (size_t)n) {
        uint64_t k = next_k++;
        if (A381400_differs(k)) {
            if (count == cap) {
                cap = cap ? cap * 2 : 1024;
                terms = (uint64_t *)realloc(terms, cap * sizeof(uint64_t));
            }
            terms[count++] = k;
        }
    }
    return (seq_t)terms[n - 1];
}
