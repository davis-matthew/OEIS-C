/*
 * A288168  Positions of 0 in A288167; complement of A288169.
 * https://oeis.org/A288168
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = position of the n-th 0 in A288167 (fixed point of
 *            00->0010, 1->000 from "00"), found by expanding the substitution
 *            and scanning
 * Range:     u8 n <= 211, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>

static unsigned char *A288168_buf = NULL;
static size_t A288168_len = 0;

static void A288168_build(size_t need)
{
    size_t cur_len = 2;
    unsigned char *cur = (unsigned char*)malloc(cur_len);
    cur[0] = 0; cur[1] = 0;
    while (cur_len < need)
    {
        size_t next_cap = cur_len * 4;
        unsigned char *next = (unsigned char*)malloc(next_cap);
        size_t i = 0, nl = 0;
        while (i < cur_len)
        {
            if (i + 1 < cur_len && cur[i] == 0 && cur[i + 1] == 0)
            {
                next[nl++] = 0; next[nl++] = 0; next[nl++] = 1; next[nl++] = 0;
                i += 2;
            }
            else if (cur[i] == 1)
            {
                next[nl++] = 0; next[nl++] = 0; next[nl++] = 0;
                ++i;
            }
            else
            {
                next[nl++] = 0;
                ++i;
            }
        }
        free(cur);
        cur = next;
        cur_len = nl;
    }
    if (A288168_buf) free(A288168_buf);
    A288168_buf = cur;
    A288168_len = cur_len;
}

seq_t a(idx_t n)
{
    size_t target = (size_t)n;
    size_t need = 2 * target + 16;
    for (;;)
    {
        if (A288168_len < need)
            A288168_build(need);
        size_t cnt = 0;
        for (size_t i = 0; i < A288168_len; i++)
        {
            if (A288168_buf[i] == 0)
            {
                cnt++;
                if (cnt == target)
                    return (seq_t)(i + 1);
            }
        }
        need = A288168_len * 2;
    }
}
