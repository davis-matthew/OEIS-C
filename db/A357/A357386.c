/*
 * A357386  a(n) is the start of the least run of exactly n consecutive
 *          positive integers with the same value of A071626, or -1 if no such
 *          run exists.
 * https://oeis.org/A357386
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = start of the least run of exactly n consecutive integers
 *            with equal A071626 values (A071626(m) = number of distinct
 *            exponents in m!); computed by an incremental sieve and a run
 *            scan with doubling limit, -1 if none found within the limit
 * Range:     u8 n <= 5, u16 n <= 74, u32 n <= 162, u64 n <= 162,
 *            u128 n <= 162, big any n
 * Validated: full, pass, 162 terms through n = 162 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

#define A357386_MAXLEN 1024

static uint64_t a357386_first[A357386_MAXLEN];
static uint64_t a357386_limit = 0;

static void a357386_compute(uint64_t L)
{
    uint32_t *spf = (uint32_t *)calloc((size_t)L + 1, sizeof(uint32_t));
    uint32_t *e = (uint32_t *)calloc((size_t)L + 1, sizeof(uint32_t));
    uint32_t *cnt = (uint32_t *)calloc((size_t)L + 2, sizeof(uint32_t));
    uint16_t *val = (uint16_t *)calloc((size_t)L + 1, sizeof(uint16_t));
    if (!spf || !e || !cnt || !val) exit(EXIT_FAILURE);

    for (uint64_t i = 2; i <= L; ++i) {
        if (spf[i] == 0) {
            for (uint64_t j = i; j <= L; j += i)
                if (spf[j] == 0) spf[j] = (uint32_t)i;
        }
    }

    uint32_t distinct = 0;
    val[1] = 0;
    for (uint64_t m = 2; m <= L; ++m) {
        uint64_t x = m;
        while (x > 1) {
            uint32_t p = spf[x];
            uint32_t v = 0;
            while (x % p == 0) { x /= p; ++v; }
            uint32_t old = e[p];
            if (old > 0) {
                if (--cnt[old] == 0) --distinct;
            }
            e[p] = old + v;
            if (cnt[old + v]++ == 0) ++distinct;
        }
        val[m] = (uint16_t)distinct;
    }

    for (int k = 0; k < A357386_MAXLEN; ++k) a357386_first[k] = 0;

    uint64_t i = 1;
    while (i <= L) {
        uint64_t j = i;
        while (j + 1 <= L && val[j + 1] == val[i]) ++j;
        if (j < L) {
            uint64_t len = j - i + 1;
            if (len < A357386_MAXLEN && a357386_first[len] == 0)
                a357386_first[len] = i;
        }
        i = j + 1;
    }

    free(spf);
    free(e);
    free(cnt);
    free(val);
    a357386_limit = L;
}

seq_t a(idx_t n)
{
    const uint64_t cap = (uint64_t)1 << 25;
    if (n < 1) return 0;
    if (n >= A357386_MAXLEN) return (seq_t)0 - 1;
    if (a357386_limit == 0) a357386_compute((uint64_t)1 << 14);
    while (a357386_first[(size_t)n] == 0 && a357386_limit < cap)
        a357386_compute(a357386_limit * 2);
    if (a357386_first[(size_t)n] == 0) return (seq_t)0 - 1;
    return (seq_t)a357386_first[(size_t)n];
}
