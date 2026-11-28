/*
 * A074278  Positions in the Kolakoski sequence A000002 when there are a
 *          multiple of 3 1's and the current term is 1.
 * https://oeis.org/A074278
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = n-th index m with A000002(m) = 1 and #{j<=m :
 *            A000002(j)=1} divisible by 3; computed by scanning the Kolakoski
 *            sequence
 * Range:     u8 n <= 42, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static unsigned char *A074278_buf = NULL;
static uint64_t A074278_cap = 0, A074278_len = 0, A074278_run = 0;
static uint64_t *A074278_res = NULL;
static uint64_t A074278_rcnt = 0, A074278_rcap = 0;
static uint64_t A074278_pos = 0, A074278_ones = 0;

static int A074278_ensure(uint64_t need)
{
    if (need + 3 > A074278_cap) {
        uint64_t nc = A074278_cap ? A074278_cap : 64;
        unsigned char *nb;
        while (nc < need + 3) nc *= 2;
        nb = (unsigned char *)realloc(A074278_buf, (size_t)nc);
        if (!nb) return 0;
        A074278_buf = nb;
        A074278_cap = nc;
    }
    return 1;
}

static int A074278_grow(uint64_t n)
{
    if (!A074278_ensure(n)) return 0;
    if (A074278_len == 0) {
        A074278_buf[1] = 1; A074278_buf[2] = 2; A074278_buf[3] = 2;
        A074278_len = 3; A074278_run = 3;
    }
    while (A074278_len < n) {
        unsigned char v = (unsigned char)((A074278_run & 1) ? 1 : 2);
        unsigned char L = A074278_buf[A074278_run];
        unsigned char k;
        if (!A074278_ensure(A074278_len + 2)) return 0;
        for (k = 0; k < L; k++) A074278_buf[++A074278_len] = v;
        A074278_run++;
    }
    return 1;
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    while (A074278_rcnt < (uint64_t)n) {
        A074278_pos++;
        if (!A074278_grow(A074278_pos)) return (seq_t)0;
        if (A074278_buf[A074278_pos] == 1) {
            A074278_ones++;
            if (A074278_ones % 3 == 0) {
                if (A074278_rcnt >= A074278_rcap) {
                    uint64_t nc = A074278_rcap ? A074278_rcap * 2 : 64;
                    uint64_t *nb = (uint64_t *)realloc(A074278_res, (size_t)(nc * sizeof(uint64_t)));
                    if (!nb) return (seq_t)0;
                    A074278_res = nb;
                    A074278_rcap = nc;
                }
                A074278_res[A074278_rcnt++] = A074278_pos;
            }
        }
    }
    return (seq_t)A074278_res[n - 1];
}
