/*
 * A104321  Smallest number m such that A104320(m)=n.
 * https://oeis.org/A104321
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = smallest m with A104320(m) = n, where A104320(m) = number
 *            of 0 digits in the ternary expansion of 2^m; computed by search,
 *            doubling 2^m in base 3^19 and recording the first m for each
 *            zero count
 * Range:     u8 n <= 52, u16 n <= 114, u32 n <= 114, u64 n <= 114,
 *            u128 n <= 114, big any n
 * Validated: full, pass, 115 terms through n = 114 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

#define A104321_MAXN 65536

static uint32_t *A104321_limb = 0;
static size_t A104321_len = 0, A104321_cap = 0;
static uint64_t A104321_m = 0;
static uint32_t *A104321_first = 0;   /* first m + 1, 0 = not found */
static unsigned char *A104321_zt = 0;

static bool A104321_init(void)
{
    if (A104321_limb) return true;
    A104321_zt = (unsigned char *)malloc(59049);
    A104321_first = (uint32_t *)calloc(A104321_MAXN, sizeof(uint32_t));
    A104321_cap = 64;
    A104321_limb = (uint32_t *)malloc(A104321_cap * sizeof(uint32_t));
    if (!A104321_zt || !A104321_first || !A104321_limb) return false;
    for (uint32_t x = 0; x < 59049; ++x) {
        uint32_t v = x;
        unsigned char c = 0;
        for (int d = 0; d < 10; ++d) { if (v % 3 == 0) ++c; v /= 3; }
        A104321_zt[x] = c;
    }
    A104321_limb[0] = 1;
    A104321_len = 1;
    A104321_m = 0;
    A104321_first[0] = 1;   /* 2^0 = 1 has 0 zeros -> m = 0 */
    return true;
}

static void A104321_step(void)
{
    const uint32_t BASE = 1162261467U;
    uint32_t carry = 0;
    for (size_t i = 0; i < A104321_len; ++i) {
        uint32_t v = A104321_limb[i] * 2U + carry;
        if (v >= BASE) { v -= BASE; carry = 1; } else carry = 0;
        A104321_limb[i] = v;
    }
    if (carry) {
        if (A104321_len >= A104321_cap) {
            A104321_cap *= 2;
            A104321_limb = (uint32_t *)realloc(A104321_limb, A104321_cap * sizeof(uint32_t));
        }
        A104321_limb[A104321_len++] = 1;
    }
    ++A104321_m;
    uint32_t top = A104321_limb[A104321_len - 1];
    uint32_t z = 0;
    while (top > 0) { if (top % 3U == 0U) ++z; top /= 3U; }
    for (size_t i = 0; i + 1 < A104321_len; ++i) {
        uint32_t v = A104321_limb[i];
        uint32_t hi = v / 59049U, lo = v - hi * 59049U;
        z += A104321_zt[lo] + A104321_zt[hi] - 1;
    }
    if (z < A104321_MAXN && A104321_first[z] == 0)
        A104321_first[z] = (uint32_t)(A104321_m + 1);
}

seq_t a(idx_t n)
{
    if (n >= A104321_MAXN) return (seq_t)0;
    if (!A104321_init()) return (seq_t)0;
    while (A104321_first[n] == 0) A104321_step();
    return (seq_t)(A104321_first[n] - 1);
}
