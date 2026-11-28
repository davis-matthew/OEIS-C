/*
 * A289072  Positions of 0 in A289071; complement of A289073.
 * https://oeis.org/A289072
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = position of the n-th 0 in A289071 (fixed point of
 *            00->0010, 01->010, 10->100 from 00); computed by building the
 *            word and scanning
 * Range:     u8 n <= 180, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *A289071_seq = NULL;
static size_t A289071_len = 0;

static void
A289071_ensure_len(idx_t target)
{
    size_t t = (size_t)target;
    if (A289071_len >= t)
        return;

    if (A289071_len == 0)
    {
        A289071_len = 2;
        A289071_seq = mem_new(seq_t, A289071_len);
        A289071_seq[0] = 0;
        A289071_seq[1] = 0;
    }

    while (A289071_len < t)
    {
        size_t cur_len = A289071_len;
        size_t new_len = 0;

        for (size_t i = 0; i + 1 < cur_len; i += 2)
        {
            seq_t x = A289071_seq[i];
            seq_t y = A289071_seq[i + 1];
            if (x == 0 && y == 0)
                new_len += 4;
            else
                new_len += 3;
        }
        new_len += (cur_len & 1);

        seq_t *new_buf = mem_new(seq_t, new_len);
        size_t pos = 0;
        for (size_t i = 0; i + 1 < cur_len; i += 2)
        {
            seq_t x = A289071_seq[i];
            seq_t y = A289071_seq[i + 1];
            if (x == 0 && y == 0)
            {
                new_buf[pos++] = 0;
                new_buf[pos++] = 0;
                new_buf[pos++] = 1;
                new_buf[pos++] = 0;
            }
            else if (x == 0 && y == 1)
            {
                new_buf[pos++] = 0;
                new_buf[pos++] = 1;
                new_buf[pos++] = 0;
            }
            else
            {
                new_buf[pos++] = 1;
                new_buf[pos++] = 0;
                new_buf[pos++] = 0;
            }
        }
        if (cur_len & 1)
            new_buf[pos++] = A289071_seq[cur_len - 1];

        mem_free(A289071_seq);
        A289071_seq = new_buf;
        A289071_len = new_len;
    }
}

seq_t a(idx_t n)
{
    if (n < 1)
        return 0;
    A289071_ensure_len(2 * n + 10);
    idx_t count = 0;
    for (size_t i = 0; i < A289071_len; i++)
    {
        if (A289071_seq[i] == 0)
        {
            count++;
            if (count == n)
                return (seq_t)(i + 1);
        }
    }
    return 0;
}
