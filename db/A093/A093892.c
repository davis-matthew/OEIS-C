/*
 * A093892  Index of first occurrence of n in A093890, or 0 if no such number
 *          exists.
 * https://oeis.org/A093892
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k >= 1 with A093890(k) = n, else 0; computed by
 *            searching k <= 10000 (cached)
 * Range:     u8 n <= 9, u16 n <= 59, u32 n <= 59, u64 n <= 59, u128 n <= 59,
 *            big any n
 * Validated: partial, pass, 60 terms through n = 59 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

#define A093892_LIM 10000
#define A093892_MAXS 60000
#define A093892_MAXC 6000

static uint32_t A093892_first[A093892_MAXC];
static bool A093892_ready = false;

static void A093892_build(void)
{
    static bool comp[A093892_MAXS + 1];
    static uint64_t r[A093892_MAXS / 64 + 2];
    static uint32_t divs[512];
    for (uint32_t i = 2; (uint64_t)i * i <= A093892_MAXS; ++i)
        if (!comp[i])
            for (uint32_t j = i * i; j <= A093892_MAXS; j += i) comp[j] = true;

    for (uint32_t k = 1; k <= A093892_LIM; ++k) {
        uint32_t dc = 0, sigma = 0;
        for (uint32_t i = 1; (uint64_t)i * i <= k; ++i) {
            if (k % i == 0) {
                divs[dc++] = i;
                if (k / i != i) divs[dc++] = k / i;
            }
        }
        for (uint32_t t = 0; t < dc; ++t) sigma += divs[t];
        uint32_t W = sigma / 64 + 1;
        for (uint32_t i = 0; i < W; ++i) r[i] = 0;
        r[0] = 1;
        for (uint32_t t = 0; t < dc; ++t) {
            uint32_t d = divs[t], ws = d / 64, bs = d % 64;
            for (uint32_t i = W; i-- > ws; ) {
                uint64_t v = r[i - ws] << bs;
                if (bs && i - ws >= 1) v |= r[i - ws - 1] >> (64 - bs);
                r[i] |= v;
            }
        }
        uint32_t cnt = 0;
        for (uint32_t s = 2; s <= sigma; ++s)
            if (!comp[s] && ((r[s / 64] >> (s % 64)) & 1)) ++cnt;
        if (cnt < A093892_MAXC && A093892_first[cnt] == 0) A093892_first[cnt] = k;
    }
    A093892_ready = true;
}

seq_t a(idx_t n)
{
    if (!A093892_ready) A093892_build();
    if (n >= A093892_MAXC) return 0;
    return (seq_t)A093892_first[n];
}
