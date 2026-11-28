/*
 * A179529  Number of terms of A083207 in 12 consecutive numbers.
 * https://oeis.org/A179529
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=n..n+11} [k is a Zumkeller number (A083207)];
 *            Zumkeller test by divisor subset-sum DP
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

static bool A179529_is_zum(uint64_t n)
{
    if (n < 6) return false;
    static uint64_t divs[8192];
    size_t cnt = 0;
    uint64_t sigma = 0;
    for (uint64_t d = 1; d * d <= n; ++d) {
        if (n % d == 0) {
            uint64_t e = n / d;
            sigma += d;
            if (e != d) sigma += e;
            if (d < n && cnt < 8192) divs[cnt++] = d;
            if (e != d && e < n && cnt < 8192) divs[cnt++] = e;
        }
    }
    if (sigma & 1) return false;
    if (sigma < 2 * n) return false;
    uint64_t t = sigma / 2 - n;   /* subset of proper divisors summing to t */
    if (t == 0) return true;
    size_t words = (size_t)(t >> 6) + 1;
    uint64_t *bits = (uint64_t *)calloc(words, sizeof(uint64_t));
    if (!bits) return false;
    bits[0] = 1ULL;
    for (size_t i = 0; i < cnt; ++i) {
        uint64_t d = divs[i];
        if (d > t) continue;
        size_t ws = (size_t)(d >> 6);
        unsigned bs = (unsigned)(d & 63ULL);
        for (size_t j = words; j-- > 0; ) {
            uint64_t v = bits[j];
            if (!v) continue;
            size_t k = j + ws;
            if (k >= words) continue;
            bits[k] |= v << bs;
            if (bs && k + 1 < words) bits[k + 1] |= v >> (64 - bs);
        }
    }
    bool ok = ((bits[t >> 6] >> (t & 63ULL)) & 1ULL) != 0;
    free(bits);
    return ok;
}

seq_t a(idx_t n)
{
    unsigned c = 0;
    for (uint64_t k = (uint64_t)n; k < (uint64_t)n + 12; ++k)
        if (A179529_is_zum(k)) ++c;
    return (seq_t)c;
}
