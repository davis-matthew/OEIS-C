/*
 * A182732  The limit of row A182730(n,.) as n-> infinity.
 * https://oeis.org/A182732
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = largest part of the n-th partition, in lexicographic
 *            order (parts nondecreasing), of a large even N into parts >= 2.
 *            Such a partition is 2^c followed by a partition of m = N-2c (m
 *            even) into parts >= 3, with m = 0, 2, 4, ... ascending. The code
 *            finds the n-th one by counting with a DP table
 * Range:     u8 n <= 88, u16 n <= 88, u32 n <= 88, u64 n <= 88, u128 n <= 88,
 *            big any n
 * Validated: partial, pass, 88 terms through n = 88 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

#define A182732_M 300

static idx_t A182732_cnt[A182732_M + 2][A182732_M + 1];
static bool A182732_ready = false;

static void A182732_init(void)
{
    const idx_t CAP = (idx_t)4000000000000000000ULL;
    int k, m;
    if (A182732_ready) return;
    for (m = 0; m <= A182732_M; ++m) A182732_cnt[A182732_M + 1][m] = 0;
    A182732_cnt[A182732_M + 1][0] = 1;
    for (k = A182732_M; k >= 3; --k) {
        for (m = 0; m <= A182732_M; ++m) {
            idx_t v = A182732_cnt[k + 1][m];
            if (m >= k) v += A182732_cnt[k][m - k];
            if (v > CAP) v = CAP;
            A182732_cnt[k][m] = v;
        }
    }
    A182732_ready = true;
}

seq_t a(idx_t n)
{
    idx_t r;
    int m;
    A182732_init();
    r = n - 1;
    if (r == 0) return (seq_t)2;
    r -= 1;
    for (m = 4; m <= A182732_M; m += 2) {
        idx_t c = A182732_cnt[3][m];
        if (r < c) {
            int s = m, minp = 3, last = 3;
            while (s > 0) {
                int p;
                for (p = minp; p <= s; ++p) {
                    idx_t w = A182732_cnt[p][s - p];
                    if (r < w) break;
                    r -= w;
                }
                last = p;
                s -= p;
                minp = p;
            }
            return (seq_t)last;
        }
        r -= c;
    }
    return (seq_t)0;
}
