/*
 * A189136  Positions of 0 in A189135; complement of A189137.
 * https://oeis.org/A189136
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k such that A189135(k) = 0, where A189135(1)=0,
 *            A189135(k)=A189135(c) if k=c^2-c+1 else 1-A189135(k-c),
 *            c=floor((1+sqrt(4k-3))/2); computed by scanning k and caching
 *            zero positions
 * Range:     u8 n <= 69, u16 n <= 69, u32 n <= 69, u64 n <= 69, u128 n <= 69,
 *            big any n
 * Validated: partial, pass, 69 terms through n = 69 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

static idx_t A189136_isqrt(idx_t x)
{
    idx_t s = (idx_t)sqrt((double)x);
    while (s > 0 && (unsigned __int128)s * s > x) s--;
    while ((unsigned __int128)(s + 1) * (s + 1) <= x) s++;
    return s;
}

static int A189136_bit(idx_t n)
{
    bool flip = false;
    while (n > 1) {
        idx_t disc = 4 * n - 3;
        idx_t s = A189136_isqrt(disc);
        idx_t cnt = (1 + s) >> 1;
        if (s * s == disc && (s & 1)) {
            n = cnt;
        } else {
            n -= cnt;
            flip = !flip;
        }
    }
    return flip ? 1 : 0;
}

static idx_t *A189136_pos = 0;
static idx_t A189136_cnt = 0;
static idx_t A189136_cap = 0;
static idx_t A189136_next = 1;

seq_t a(idx_t n)
{
    while (A189136_cnt < n) {
        idx_t k = A189136_next++;
        if (A189136_bit(k) == 0) {
            if (A189136_cnt == A189136_cap) {
                idx_t nc = A189136_cap ? A189136_cap * 2 : 1024;
                idx_t *np = (idx_t *)malloc(nc * sizeof(idx_t));
                for (idx_t i = 0; i < A189136_cnt; i++) np[i] = A189136_pos[i];
                if (A189136_pos) free(A189136_pos);
                A189136_pos = np;
                A189136_cap = nc;
            }
            A189136_pos[A189136_cnt++] = k;
        }
    }
    return (seq_t)A189136_pos[n - 1];
}
