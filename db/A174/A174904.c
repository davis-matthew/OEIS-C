/*
 * A174904  Smallest number m such that A174903(m) = n.
 * https://oeis.org/A174904
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = min{ m : A174903(m) = n }, found by an incremental search
 *            with an spf sieve; A174903(m) counts divisors d of m whose next
 *            larger divisor is < 2d
 * Range:     u8 n <= 7, u16 n <= 33, u32 n <= 43, u64 n <= 43, u128 n <= 43,
 *            big any n
 * Validated: partial, pass, 44 terms through n = 43 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

static int A174904_cmp(const void *a, const void *b)
{
    uint64_t x = *(const uint64_t *)a, y = *(const uint64_t *)b;
    return (x > y) - (x < y);
}

static uint32_t *A174904_spf = NULL;
static uint64_t A174904_lim = 0;
static uint64_t A174904_cur = 1;
static uint64_t A174904_first[256];
static bool A174904_have[256];

static void A174904_grow(void)
{
    uint64_t nl = A174904_lim ? A174904_lim * 2 : 65536;
    uint32_t *p = (uint32_t *)realloc(A174904_spf, (size_t)(nl + 1) * sizeof(uint32_t));
    if (!p) abort();
    A174904_spf = p;
    A174904_lim = nl;
    for (uint64_t i = 0; i <= nl; ++i) p[i] = 0;
    for (uint64_t i = 2; i <= nl; ++i) {
        if (p[i] == 0) {
            for (uint64_t j = i; j <= nl; j += i)
                if (p[j] == 0) p[j] = (uint32_t)i;
        }
    }
}

static unsigned A174904_count(uint64_t m)
{
    static uint64_t divs[8192];
    size_t cnt = 1;
    divs[0] = 1;
    uint64_t x = m;
    while (x > 1) {
        uint64_t p = A174904_spf[x];
        int e = 0;
        while (x % p == 0) { x /= p; ++e; }
        size_t base = cnt;
        uint64_t pw = 1;
        for (int k = 1; k <= e; ++k) {
            pw *= p;
            for (size_t i = 0; i < base; ++i)
                divs[cnt++] = divs[i] * pw;
        }
    }
    qsort(divs, cnt, sizeof(uint64_t), A174904_cmp);
    unsigned r = 0;
    for (size_t i = 0; i + 1 < cnt; ++i)
        if (divs[i + 1] < 2 * divs[i]) ++r;
    return r;
}

seq_t a(idx_t n)
{
    if (n >= 256) return 0;
    while (!A174904_have[n]) {
        if (A174904_cur > A174904_lim) A174904_grow();
        unsigned c = A174904_count(A174904_cur);
        if (c < 256 && !A174904_have[c]) {
            A174904_have[c] = true;
            A174904_first[c] = A174904_cur;
        }
        ++A174904_cur;
    }
    return (seq_t)A174904_first[n];
}
