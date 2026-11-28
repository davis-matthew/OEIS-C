/*
 * A087599  Smallest nonzero n-digit term of A087597, or 0 if no such number
 *          exists.
 * https://oeis.org/A087599
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, nonn
 * Formula:   search: a(n) = smallest triangular t = k*(k+1)/2 with exactly n
 *            decimal digits such that A040115(t) is also triangular (i.e. the
 *            smallest n-digit term of A087597), or 0 if none exists
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 10, u64 n <= 19, u128 n <= 19,
 *            big any n
 * Validated: partial, pass, 19 terms through n = 19 (2026-11-21)
 * Helpers:   isqrt_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/isqrt_u128.h"

static uint32_t A087599_T4[10000];
static uint32_t A087599_Ttop[10000];
static bool A087599_sq63[63], A087599_sq65[65], A087599_sq11[11], A087599_sq17[17];
static bool *A087599_tri6 = NULL; /* residues mod 10^6 that are triangular */
static bool A087599_init = false;
static uint64_t A087599_memo[21];
static bool A087599_have[21];

static uint32_t A087599_absd(uint32_t x, uint32_t y)
{
    return x > y ? x - y : y - x;
}

static void A087599_setup(void)
{
    uint32_t c, i;
    for (c = 0; c < 10000; ++c) {
        uint32_t d3 = c / 1000, d2 = (c / 100) % 10, d1 = (c / 10) % 10, d0 = c % 10;
        A087599_T4[c] = A087599_absd(d3, d2) * 100 + A087599_absd(d2, d1) * 10
                        + A087599_absd(d1, d0);
        if (c < 10) A087599_Ttop[c] = 0;
        else if (c < 100) A087599_Ttop[c] = A087599_absd(d1, d0);
        else if (c < 1000) A087599_Ttop[c] = A087599_absd(d2, d1) * 10 + A087599_absd(d1, d0);
        else A087599_Ttop[c] = A087599_T4[c];
    }
    for (i = 0; i < 63; ++i) A087599_sq63[(i * i) % 63] = true;
    for (i = 0; i < 65; ++i) A087599_sq65[(i * i) % 65] = true;
    for (i = 0; i < 11; ++i) A087599_sq11[(i * i) % 11] = true;
    for (i = 0; i < 17; ++i) A087599_sq17[(i * i) % 17] = true;
    A087599_tri6 = (bool *)calloc(1000000, sizeof(bool));
    if (A087599_tri6) {
        uint64_t j;
        for (j = 0; j < 2000000; ++j)
            A087599_tri6[(j * (j + 1) / 2) % 1000000] = true;
    }
    A087599_init = true;
}

/* A040115 of t, computed in 4-digit chunks */
static uint64_t A087599_D(uint64_t t)
{
    if (t < 10000) return A087599_Ttop[t];
    uint64_t c = t % 10000;
    t /= 10000;
    uint64_t res = A087599_T4[c];
    uint64_t mult = 1;
    for (;;) {
        uint64_t c2 = t % 10000;
        t /= 10000;
        res += (uint64_t)A087599_absd((uint32_t)(c2 % 10), (uint32_t)(c / 1000)) * 1000 * mult;
        mult *= 10000;
        if (t == 0) {
            res += (uint64_t)A087599_Ttop[c2] * mult;
            break;
        }
        res += (uint64_t)A087599_T4[c2] * mult;
        c = c2;
    }
    return res;
}

static bool A087599_is_tri(uint64_t x)
{
    if (!A087599_sq63[(8 * (x % 63) + 1) % 63]) return false;
    if (!A087599_sq65[(8 * (x % 65) + 1) % 65]) return false;
    if (!A087599_sq11[(8 * (x % 11) + 1) % 11]) return false;
    if (!A087599_sq17[(8 * (x % 17) + 1) % 17]) return false;
    unsigned __int128 s = (unsigned __int128)x * 8 + 1;
    unsigned __int128 r = isqrt_u128(s);
    return r * r == s;
}

seq_t a(idx_t n)
{
    if (n < 1 || n > 19) return 0;
    if (!A087599_init) A087599_setup();
    if (A087599_have[n]) return (seq_t)A087599_memo[n];

    uint64_t lo = 1, hi;
    uint64_t i;
    for (i = 1; i < n; ++i) lo *= 10;
    hi = lo * 10; /* n <= 19 so fits in u64 */
    uint64_t k = (uint64_t)isqrt_u128((unsigned __int128)lo * 2);
    while (k > 0 && k * (k + 1) / 2 >= lo) --k;
    while (k * (k + 1) / 2 < lo) ++k;
    uint64_t t = k * (k + 1) / 2;
    uint64_t result = 0;
    bool filt = (n >= 8) && A087599_tri6 != NULL;
    while (t < hi) {
        bool ok = true;
        if (filt) {
            uint32_t d6 = A087599_T4[(t / 1000) % 10000] * 1000u + A087599_T4[t % 10000];
            ok = A087599_tri6[d6];
        }
        if (ok && A087599_is_tri(A087599_D(t))) {
            result = t;
            break;
        }
        ++k;
        t += k;
    }
    A087599_memo[n] = result;
    A087599_have[n] = true;
    return (seq_t)result;
}
