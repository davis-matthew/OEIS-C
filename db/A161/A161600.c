/*
 * A161600  Nonprime numbers such that TITO(n) = n, where TITO(n) =
 *          A161594(n).
 * https://oeis.org/A161600
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th nonprime m (m=1 included) with A161594(m) = m, where
 *            A161594(m) = R(prod R(p)^e) over m = prod p^e, R = digit
 *            reversal; found by increasing search, cached
 * Range:     u8 n <= 31, u16 n <= 883, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   factor_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "../utils/factor_u64.h"

static unsigned __int128 tito_rev(unsigned __int128 v)
{
    unsigned __int128 r = 0;
    while (v > 0) {
        r = r * 10 + (unsigned)(v % 10);
        v /= 10;
    }
    return r;
}

static bool tito_fixed(uint64_t m)
{
    uint64_t pr[64];
    uint64_t ex[64];
    size_t cnt = 0;
    factor_u64(m, pr, ex, &cnt);
    if (cnt == 1 && ex[0] == 1) return false; /* prime */
    unsigned __int128 prod = 1;
    for (size_t i = 0; i < cnt; ++i) {
        unsigned __int128 rp = tito_rev((unsigned __int128)pr[i]);
        for (uint64_t e = 0; e < ex[i]; ++e) prod *= rp;
    }
    return tito_rev(prod) == (unsigned __int128)m;
}

static uint64_t *tito_terms = NULL;
static size_t tito_count = 0;
static size_t tito_cap = 0;
static uint64_t tito_next = 1;

seq_t a(idx_t n)
{
    while (tito_count < (size_t)n) {
        if (tito_fixed(tito_next)) {
            if (tito_count == tito_cap) {
                tito_cap = tito_cap ? tito_cap * 2 : 256;
                tito_terms = (uint64_t *)realloc(tito_terms, tito_cap * sizeof(uint64_t));
            }
            tito_terms[tito_count++] = tito_next;
        }
        tito_next++;
    }
    return (seq_t)tito_terms[n - 1];
}
