/*
 * A014407  Numbers k such that s(j) < s(k) for all j < k, where s = A014405.
 * https://oeis.org/A014407
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search, not a closed form. a(n) is the n-th record position of s
 *            = A014405 (with a(1) = 1). s(x) is built with a segmented sieve
 *            over x: for odd k >= 3 with x = k*m, s(x) gets
 *            floor((m-1)/((k-1)/2)); for even k >= 4 with x = (k/2)*m and D =
 *            floor((m-2)/(k-1)), s(x) gets (D+1)/2 if m is odd and D/...
 * Range:     u8 n <= 27, u16 n <= 161, u32 n <= 622, u64 n <= 622,
 *            u128 n <= 622, big any n
 * Validated: full, pass, 622 terms through n = 622 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define A014407_BS 65536

static uint32_t A014407_blk[A014407_BS];
static uint64_t *A014407_rec = 0;
static uint64_t A014407_cnt = 0, A014407_cap = 0;
static uint64_t A014407_pos = 1;   /* next x to process */
static uint64_t A014407_best = 0;

static void A014407_push(uint64_t x)
{
    if (A014407_cnt == A014407_cap) {
        A014407_cap = A014407_cap ? A014407_cap * 2 : 1024;
        A014407_rec = (uint64_t *)realloc(A014407_rec, A014407_cap * sizeof(uint64_t));
    }
    A014407_rec[A014407_cnt++] = x;
}

static void A014407_block(void)
{
    uint64_t L = A014407_pos, R = L + A014407_BS;   /* block [L, R) */
    uint32_t *b = A014407_blk;
    memset(b, 0, sizeof(A014407_blk));

    for (uint64_t k = 3; k * (k + 1) / 2 < R; ++k) {
        if (k & 1) {
            uint64_t h = (k - 1) / 2;
            uint64_t mp = (L + k - 1) / k;
            if (mp < h + 1) mp = h + 1;
            uint64_t x = mp * k;
            if (x >= R) continue;
            uint64_t q = (mp - 1) / h, r = (mp - 1) % h;
            for (; x < R; x += k) {
                b[x - L] += (uint32_t)q;
                if (++r == h) { r = 0; ++q; }
            }
        } else {
            uint64_t h = k / 2, km = k - 1;
            uint64_t m = (L + h - 1) / h;
            if (m < k + 1) m = k + 1;
            uint64_t x = m * h;
            if (x >= R) continue;
            uint64_t D = (m - 2) / km, r = (m - 2) % km;
            for (; x < R; x += h, ++m) {
                b[x - L] += (uint32_t)((m & 1) ? (D + 1) / 2 : D / 2);
                if (++r == km) { r = 0; ++D; }
            }
        }
    }

    for (uint64_t x = L; x < R; ++x) {
        uint64_t s = b[x - L];
        if (x == 1 || s > A014407_best) {
            A014407_best = s;
            A014407_push(x);
        }
    }
    A014407_pos = R;
}

seq_t a(idx_t n)
{
    while (A014407_cnt < (uint64_t)n)
        A014407_block();
    return (seq_t)A014407_rec[n - 1];
}
