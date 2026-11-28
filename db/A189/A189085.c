/*
 * A189085  Positions of 0 in A189084; complement of A189086.
 * https://oeis.org/A189085
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k with A189084(k) = 0, where A189084(1)=0,
 *            A189084(floor(k*sqrt(3)))=A189084(k),
 *            A189084(v(k))=1-A189084(k), v = complement of floor(k*sqrt(3));
 *            computed by a scan, with a positions cache
 * Range:     u8 n <= 78, u16 n <= 78, u32 n <= 78, u64 n <= 78, u128 n <= 78,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 78 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <math.h>

static uint64_t A189085_isq(uint64_t x)
{
    uint64_t r = (uint64_t)sqrt((double)x);
    while (r * r > x) r--;
    while ((r + 1) * (r + 1) <= x) r++;
    return r;
}

static int A189085_bit(uint64_t m)
{
    int parity = 0;
    while (m > 1) {
        uint64_t c  = A189085_isq((m + 1) * (m + 1) / 3);
        uint64_t cp = A189085_isq(m * m / 3);
        if (c > cp) {
            m = c;
        } else {
            m = m - c;
            parity ^= 1;
        }
    }
    return parity;
}

static uint64_t *A189085_pos = NULL;
static uint64_t A189085_cnt = 0, A189085_cap = 0, A189085_next = 1;

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    while (A189085_cnt < (uint64_t)n) {
        if (A189085_cnt == A189085_cap) {
            A189085_cap = A189085_cap ? A189085_cap * 2 : 256;
            A189085_pos = (uint64_t *)realloc(A189085_pos, A189085_cap * sizeof(uint64_t));
        }
        if (A189085_bit(A189085_next) == 0)
            A189085_pos[A189085_cnt++] = A189085_next;
        A189085_next++;
    }
    return (seq_t)A189085_pos[n - 1];
}
