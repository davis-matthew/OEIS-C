/*
 * A316331  a(n) = A000085(4*n+1)/2^n.
 * https://oeis.org/A316331
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000085(4*n+1)/2^n, where A000085(m) = A000085(m-1) +
 *            (m-1)*A000085(m-2), A000085(0) = A000085(1) = 1
 * Range:     u8 n <= 1, u16 n <= 2, u32 n <= 5, u64 n <= 8, u128 n <= 14,
 *            big any n
 * Validated: full, pass, 211 terms through n = 210 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

/* The big intermediate A000085(4n+1) is held in base-2^16 native limbs.
   This keeps it exact even when it overflows seq_t but a(n) still fits. */
seq_t a(idx_t n)
{
    size_t m = (size_t)(4 * n + 1);
    size_t L = m + 6;
    uint32_t *prev = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint32_t *cur = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint32_t *nxt = (uint32_t *)calloc(L, sizeof(uint32_t));
    size_t len = 1, i, j;
    seq_t res;
    prev[0] = 1;
    cur[0] = 1;
    for (i = 2; i <= m; i++) {
        uint64_t carry = 0;
        uint64_t mult = (uint64_t)(i - 1);
        uint32_t *t;
        for (j = 0; j < len || carry; j++) {
            uint64_t v = carry + (uint64_t)(mult * (uint64_t)prev[j]) + (uint64_t)cur[j];
            nxt[j] = (uint32_t)(v & 0xFFFF);
            carry = v >> 16;
            if (j + 1 > len) len = j + 1;
        }
        for (j = len; j < L && nxt[j]; j++) nxt[j] = 0;
        t = prev; prev = cur; cur = nxt; nxt = t;
        for (j = len; j < L; j++) nxt[j] = 0;
    }
    /* divide by 2^n */
    {
        size_t ls = (size_t)(n / 16);
        unsigned bs = (unsigned)(n % 16);
        size_t top = len;
        res = 0;
        for (j = top; j-- > 0; ) {
            uint32_t lo = (j >= ls) ? cur[j] : 0;
            uint32_t v;
            /* limb j of shifted value = from source limbs j+ls, j+ls+1 */
            size_t s0 = j + ls, s1 = j + ls + 1;
            uint32_t x0 = (s0 < len) ? cur[s0] : 0;
            uint32_t x1 = (s1 < len) ? cur[s1] : 0;
            (void)lo;
            v = ((x0 >> bs) | (x1 << (16 - bs))) & 0xFFFF;
            res <<= 16;
            res += (seq_t)v;
        }
    }
    free(prev);
    free(cur);
    free(nxt);
    return res;
}
