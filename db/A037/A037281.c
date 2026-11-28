/*
 * A037281  Number of iterations of transformation in A037280 needed to reach
 *          1 or a prime, or -1 if no such number exists.
 * https://oeis.org/A037281
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, more
 * Formula:   a(n) = number of iterations of the A037280 map (concatenate
 *            nontrivial divisors, strip factors of 2) needed to reach 1 or a
 *            prime, starting from n; -1 if none (iteration diverges/overflows
 *            64 bits). Computed by direct iteration
 * Range:     u8 n <= 11, u16 n <= 11, u32 n <= 11, u64 n <= 11, u128 n <= 11,
 *            big any n
 * Validated: partial, pass, 11 terms through n = 11 (2026-11-21)
 * Helpers:   factor_u64, is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include "../utils/factor_u64.h"
#include "../utils/is_prime.h"

static int A037281_cmp(const void *p1, const void *p2)
{
    uint64_t x = *(const uint64_t *)p1;
    uint64_t y = *(const uint64_t *)p2;
    return (x < y) ? -1 : (x > y);
}

/* returns false on overflow of 64 bits */
static bool A037281_step(uint64_t nn, uint64_t *out)
{
    uint64_t primes[40], exps[40];
    size_t fc = 0;
    factor_u64(nn, primes, exps, &fc);

    size_t total = 1;
    for (size_t i = 0; i < fc; ++i) total *= (size_t)(exps[i] + 1);

    uint64_t *divs = (uint64_t *)malloc(total * sizeof(uint64_t));
    if (!divs) return false;
    size_t dc = 1;
    divs[0] = 1;
    for (size_t i = 0; i < fc; ++i) {
        uint64_t power = 1;
        size_t cur = dc;
        for (uint64_t e = 1; e <= exps[i]; ++e) {
            power *= primes[i];
            for (size_t j = 0; j < cur; ++j) divs[dc++] = divs[j] * power;
        }
    }
    qsort(divs, dc, sizeof(uint64_t), A037281_cmp);

    unsigned __int128 val = 0;
    const unsigned __int128 LIM = (unsigned __int128)UINT64_MAX;
    bool ok = true;
    for (size_t i = 0; i < dc && ok; ++i) {
        uint64_t d = divs[i];
        if (d == 1 || d == nn) continue;
        uint64_t t = d;
        while (t) {
            if (val > LIM / 10) { ok = false; break; }
            val *= 10;
            t /= 10;
        }
        if (!ok) break;
        val += d;
        if (val > LIM) ok = false;
    }
    free(divs);
    if (!ok) return false;
    uint64_t v = (uint64_t)val;
    while ((v & 1) == 0) v >>= 1;
    *out = v;
    return true;
}

seq_t a(idx_t n)
{
    uint64_t v = (uint64_t)n;
    long long count = 0;
    while (v != 1 && !is_prime(v)) {
        uint64_t nx;
        if (count > 200 || !A037281_step(v, &nx)) return (seq_t)0 - (seq_t)1;
        v = nx;
        ++count;
    }
    return (seq_t)count;
}
