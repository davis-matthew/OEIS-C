/*
 * A277807  Numbers n such that A048720(n, A065621(n)) is a perfect square,
 *          but n is not in A023758.
 * https://oeis.org/A277807
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   search over odd m that are not of the form 2^k-1, keeping those
 *            for which A048720(m, A065621(m)) is a perfect square. For odd m,
 *            A065621(m) = m XOR 2m XOR 2, so over GF(2) the carryless product
 *            is m^2 XOR 2*m^2 XOR 2m, and the GF(2) square m^2 just spreads
 *            the bits of m. The terms are {t*2^j : t...
 * Range:     u8 n <= 2, u16 n <= 19, u32 n <= 57, u64 n <= 57, u128 n <= 57,
 *            big any n
 * Validated: full, pass, 57 terms through n = 57 (2026-11-26)
 * Helpers:   isqrt_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/isqrt_u64.h"

#define A277807_MAXODD 4096
#define A277807_MOD 45045ULL   /* 63 * 65 * 11 */

static uint64_t A277807_odd[A277807_MAXODD];
static int A277807_cnt = 0;
static uint64_t A277807_lim = 0;
static bool A277807_tab_ready = false;
static bool A277807_qr63[63], A277807_qr65[65], A277807_qr11[11];

static void A277807_init_tabs(void)
{
    int i;
    for (i = 0; i < 63; i++) A277807_qr63[(i * i) % 63] = true;
    for (i = 0; i < 65; i++) A277807_qr65[(i * i) % 65] = true;
    for (i = 0; i < 11; i++) A277807_qr11[(i * i) % 11] = true;
    A277807_tab_ready = true;
}

/* spread bits of a 32-bit value: GF(2) square */
static uint64_t A277807_spread(uint64_t x)
{
    x &= 0xFFFFFFFFULL;
    x = (x | (x << 16)) & 0x0000FFFF0000FFFFULL;
    x = (x | (x << 8))  & 0x00FF00FF00FF00FFULL;
    x = (x | (x << 4))  & 0x0F0F0F0F0F0F0F0FULL;
    x = (x | (x << 2))  & 0x3333333333333333ULL;
    x = (x | (x << 1))  & 0x5555555555555555ULL;
    return x;
}

static bool A277807_sq(uint64_t p)
{
    if ((p & 7) != 1) return false;          /* odd squares are 1 mod 8 */
    uint64_t r = p % A277807_MOD;
    if (!A277807_qr63[r % 63]) return false;
    if (!A277807_qr65[r % 65]) return false;
    if (!A277807_qr11[r % 11]) return false;
    uint64_t s = isqrt_u64(p);
    return s * s == p;
}

/* m odd, m < 2^31 */
static bool A277807_test(uint64_t m)
{
    uint64_t s = A277807_spread(m);
    uint64_t p = s ^ (s << 1) ^ (m << 1);
    return A277807_sq(p);
}

static uint64_t A277807_count(uint64_t v)
{
    uint64_t c = 0;
    int i;
    for (i = 0; i < A277807_cnt; i++) {
        uint64_t t = A277807_odd[i];
        if (t > v) break;
        for (;;) {
            c++;
            if (t > v / 2) break;
            t <<= 1;
        }
    }
    return c;
}

seq_t a(idx_t n)
{
    if (!A277807_tab_ready) A277807_init_tabs();
    if (A277807_lim == 0) A277807_lim = 1;
    while (A277807_count(A277807_lim) < (uint64_t)n) {
        uint64_t from = A277807_lim + 1;
        uint64_t to = A277807_lim * 2;
        uint64_t m;
        if (to < 1024) to = 1024;
        if (to >= (1ULL << 31)) to = (1ULL << 31) - 1;
        if ((from & 1) == 0) from++;
        for (m = from; m <= to; m += 2) {
            if ((m & (m + 1)) == 0) continue;
            if (A277807_test(m) && A277807_cnt < A277807_MAXODD)
                A277807_odd[A277807_cnt++] = m;
        }
        if (to <= A277807_lim) break;
        A277807_lim = to;
    }
    uint64_t lo = 1, hi = A277807_lim;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        if (A277807_count(mid) >= (uint64_t)n) hi = mid;
        else lo = mid + 1;
    }
    return (seq_t)lo;
}
