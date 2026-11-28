/*
 * A122829  Position of first occurrence of n in A121382.
 * https://oeis.org/A122829
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k such that A121382(k) = n; found by a scan over k
 *            with a smallest-prime-factor sieve and a table of first
 *            occurrences
 * Range:     u8 n <= 9, u16 n <= 43, u32 n <= 43, u64 n <= 43, u128 n <= 43,
 *            big any n
 * Validated: partial, pass, 43 terms through n = 43 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>

#define A122829_TAB 8192

static uint64_t A122829_first[A122829_TAB];
static uint64_t A122829_next = 1;
static uint32_t *A122829_spf = NULL;
static uint64_t A122829_lim = 0;

static void A122829_grow(void)
{
    uint64_t nl = A122829_lim ? A122829_lim * 2 : 1 << 16;
    uint32_t *p = (uint32_t *)malloc((nl + 1) * sizeof(uint32_t));
    for (uint64_t i = 0; i <= nl; ++i) p[i] = 0;
    for (uint64_t i = 2; i <= nl; ++i) {
        if (p[i] == 0) {
            for (uint64_t j = i; j <= nl; j += i)
                if (p[j] == 0) p[j] = (uint32_t)i;
        }
    }
    if (A122829_spf) free(A122829_spf);
    A122829_spf = p;
    A122829_lim = nl;
}

static uint64_t A122829_count(uint64_t k)
{
    static uint64_t divs[A122829_TAB];
    static uint64_t pp[64];
    size_t nd = 1, np = 0;
    divs[0] = 1;
    uint64_t t = k;
    while (t > 1) {
        uint64_t p = A122829_spf[t];
        uint64_t pe = 1;
        while (t % p == 0) { t /= p; pe *= p; }
        pp[np++] = pe;
        size_t cur = nd;
        uint64_t mult = 1;
        /* multiply by p^j for j=1..e */
        uint64_t e = pe;
        while (mult < e) {
            mult *= p;
            for (size_t i = 0; i < cur; ++i)
                divs[nd++] = divs[i] * mult;
        }
    }
    uint64_t count = 0;
    /* unitary divisors y: iterate by subset of prime powers */
    for (uint64_t mask = 0; mask < ((uint64_t)1 << np); ++mask) {
        uint64_t y = 1;
        for (size_t i = 0; i < np; ++i)
            if ((mask >> i) & 1) y *= pp[i];
        uint64_t m = k / y;
        uint64_t bound = m / y;
        if (y < bound) bound = y;
        for (size_t i = 0; i < nd; ++i) {
            uint64_t x = divs[i];
            if (x <= bound && m % x == 0) ++count;
        }
    }
    return count;
}

seq_t a(idx_t n)
{
    if (n == 0 || n >= A122829_TAB) return 0;
    while (A122829_first[n] == 0) {
        uint64_t k = A122829_next;
        while (k > A122829_lim) A122829_grow();
        uint64_t c = A122829_count(k);
        if (c < A122829_TAB && A122829_first[c] == 0) A122829_first[c] = k;
        A122829_next = k + 1;
    }
    return (seq_t)A122829_first[n];
}
