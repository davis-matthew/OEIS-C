/*
 * A264973  Trajectory of 262 under permutation A264966: a(0) = 262; for n >=
 *          1, a(n) = A264966(a(n-1)).
 * https://oeis.org/A264973
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(0) = 262; for n >= 1, a(n) = A264966(a(n-1)), where A264966(x)
 *            = A057889(A263273(x)): reverse the base-3 digits of x (keeping
 *            trailing zeros in place), then do the same in base 2. The
 *            trajectory is iterated in an internal multi-limb integer, so
 *            intermediate values that do not fit in seq_t do no...
 * Range:     u8 none, u16 n <= 69, u32 n <= 174, u64 n <= 466, u128 n <= 1000,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

static uint32_t *A264973_L = NULL;   /* little-endian 32-bit limbs */
static size_t A264973_nl = 0, A264973_cap = 0;
static idx_t A264973_cn = 0;
static bool A264973_init = false;

static void A264973_reserve(size_t need)
{
    if (need > A264973_cap) {
        size_t nc = A264973_cap ? A264973_cap : 4;
        while (nc < need) nc *= 2;
        A264973_L = (uint32_t *)realloc(A264973_L, nc * sizeof(uint32_t));
        A264973_cap = nc;
    }
}

static void A264973_muladd(uint32_t m, uint32_t add)
{
    uint64_t carry = add;
    for (size_t i = 0; i < A264973_nl; i++) {
        uint64_t t = (uint64_t)A264973_L[i] * m + carry;
        A264973_L[i] = (uint32_t)t;
        carry = t >> 32;
    }
    if (carry) {
        A264973_reserve(A264973_nl + 1);
        A264973_L[A264973_nl++] = (uint32_t)carry;
    }
}

static void A264973_step(void)
{
    size_t nl = A264973_nl;
    if (nl == 0) return;

    /* --- base-3 digits (least significant first) --- */
    const uint64_t P = 3486784401ULL; /* 3^20 */
    uint32_t *tmp = (uint32_t *)malloc(nl * sizeof(uint32_t));
    memcpy(tmp, A264973_L, nl * sizeof(uint32_t));
    size_t dcap = 21 * nl + 21;
    unsigned char *d = (unsigned char *)malloc(dcap);
    size_t k = 0, tl = nl;
    while (tl > 0) {
        uint64_t rem = 0;
        for (size_t i = tl; i-- > 0;) {
            uint64_t cur = (rem << 32) | tmp[i];
            tmp[i] = (uint32_t)(cur / P);
            rem = cur % P;
        }
        while (tl > 0 && tmp[tl - 1] == 0) tl--;
        for (int j = 0; j < 20; j++) {
            d[k++] = (unsigned char)(rem % 3);
            rem /= 3;
        }
    }
    free(tmp);
    while (k > 0 && d[k - 1] == 0) k--;

    /* --- adjusted reverse in base 3 --- */
    size_t tz = 0;
    while (d[tz] == 0) tz++;
    unsigned char *e = (unsigned char *)malloc(k);
    for (size_t i = 0; i < tz; i++) e[i] = 0;
    for (size_t j = 0; tz + j < k; j++) e[tz + j] = d[k - 1 - j];
    free(d);

    A264973_nl = 0;
    for (size_t i = k; i-- > 0;) A264973_muladd(3, e[i]);
    free(e);

    /* --- adjusted reverse in base 2 --- */
    nl = A264973_nl;
    uint32_t top = A264973_L[nl - 1];
    size_t tb = 0;
    while (top) { tb++; top >>= 1; }
    size_t B = (nl - 1) * 32 + tb;
    size_t tz2 = 0;
    while (((A264973_L[tz2 >> 5] >> (tz2 & 31)) & 1u) == 0) tz2++;
    uint32_t *N = (uint32_t *)calloc(nl, sizeof(uint32_t));
    for (size_t j = 0; tz2 + j < B; j++) {
        size_t src = B - 1 - j, dst = tz2 + j;
        if ((A264973_L[src >> 5] >> (src & 31)) & 1u)
            N[dst >> 5] |= (uint32_t)1u << (dst & 31);
    }
    memcpy(A264973_L, N, nl * sizeof(uint32_t));
    free(N);
    while (A264973_nl > 0 && A264973_L[A264973_nl - 1] == 0) A264973_nl--;
}

seq_t a(idx_t n)
{
    if (!A264973_init || n < A264973_cn) {
        A264973_reserve(4);
        A264973_L[0] = 262;
        A264973_nl = 1;
        A264973_cn = 0;
        A264973_init = true;
    }
    while (A264973_cn < n) {
        A264973_step();
        A264973_cn++;
    }
    seq_t r = 0;
    for (size_t i = A264973_nl; i-- > 0;) {
        r = r * 65536;
        r = r * 65536;
        r += (seq_t)A264973_L[i];
    }
    return r;
}
