/*
 * A087600  Largest n-digit term of A087597, or 0 if no such number exists.
 * https://oeis.org/A087600
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, nonn
 * Formula:   a(n) = largest n-digit triangular number t such that A040115(t)
 *            is triangular (0 if none); found by searching downward from 10^n
 * Range:     u8 n <= 2, u16 n <= 4, u32 n <= 9, u64 n <= 19, u128 n <= 19,
 *            big any n
 * Validated: partial, pass, 19 terms through n = 19 (2026-11-21)
 * Helpers:   isqrt_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "../utils/isqrt_u128.h"

static uint32_t A087600_T4[10000];
static uint32_t A087600_Ttop[10000];
static bool A087600_sq63[63], A087600_sq65[65], A087600_sq11[11], A087600_sq17[17];
static bool A087600_init = false;

static uint32_t A087600_absd(uint32_t x, uint32_t y)
{
    return x > y ? x - y : y - x;
}

static void A087600_setup(void)
{
    uint32_t c, i;
    for (c = 0; c < 10000; ++c) {
        uint32_t d3 = c / 1000, d2 = (c / 100) % 10, d1 = (c / 10) % 10, d0 = c % 10;
        A087600_T4[c] = A087600_absd(d3, d2) * 100 + A087600_absd(d2, d1) * 10
                        + A087600_absd(d1, d0);
        if (c < 10) A087600_Ttop[c] = 0;
        else if (c < 100) A087600_Ttop[c] = A087600_absd(d1, d0);
        else if (c < 1000) A087600_Ttop[c] = A087600_absd(d2, d1) * 10 + A087600_absd(d1, d0);
        else A087600_Ttop[c] = A087600_T4[c];
    }
    for (i = 0; i < 63; ++i) A087600_sq63[(i * i) % 63] = true;
    for (i = 0; i < 65; ++i) A087600_sq65[(i * i) % 65] = true;
    for (i = 0; i < 11; ++i) A087600_sq11[(i * i) % 11] = true;
    for (i = 0; i < 17; ++i) A087600_sq17[(i * i) % 17] = true;
    A087600_init = true;
}

static uint64_t A087600_D(uint64_t t)
{
    if (t < 10000) return A087600_Ttop[t];
    uint64_t c = t % 10000;
    t /= 10000;
    uint64_t res = A087600_T4[c];
    uint64_t mult = 1;
    for (;;) {
        uint64_t c2 = t % 10000;
        t /= 10000;
        res += (uint64_t)A087600_absd((uint32_t)(c2 % 10), (uint32_t)(c / 1000)) * 1000 * mult;
        mult *= 10000;
        if (t == 0) {
            res += (uint64_t)A087600_Ttop[c2] * mult;
            break;
        }
        res += (uint64_t)A087600_T4[c2] * mult;
        c = c2;
    }
    return res;
}

static bool A087600_is_tri(uint64_t x)
{
    if (!A087600_sq63[(8 * (x % 63) + 1) % 63]) return false;
    if (!A087600_sq65[(8 * (x % 65) + 1) % 65]) return false;
    if (!A087600_sq11[(8 * (x % 11) + 1) % 11]) return false;
    if (!A087600_sq17[(8 * (x % 17) + 1) % 17]) return false;
    unsigned __int128 s = (unsigned __int128)x * 8 + 1;
    unsigned __int128 r = isqrt_u128(s);
    return r * r == s;
}

static uint64_t A087600_cache[20];
static bool A087600_have[20];

seq_t a(idx_t n)
{
    if (n < 1 || n > 19) return 0;
    if (A087600_have[n]) return (seq_t)A087600_cache[n];
    if (!A087600_init) A087600_setup();
    uint64_t lo = 1, i;
    for (i = 1; i < n; ++i) lo *= 10;
    uint64_t hi = lo * 10 - 1;
    unsigned __int128 s = (unsigned __int128)hi * 8 + 1;
    uint64_t k = (uint64_t)((isqrt_u128(s) - 1) / 2);
    while ((unsigned __int128)k * (k + 1) / 2 > hi) --k;
    uint64_t t = (uint64_t)((unsigned __int128)k * (k + 1) / 2);
    uint64_t res = 0;
    while (k > 0 && t >= lo) {
        if (A087600_is_tri(A087600_D(t))) { res = t; break; }
        t -= k;
        --k;
    }
    A087600_cache[n] = res;
    A087600_have[n] = true;
    return (seq_t)res;
}
