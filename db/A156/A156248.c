/*
 * A156248  a(n) = Sum_{k=1..n} (-1)^k*A000002(2*k).
 * https://oeis.org/A156248
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = Sum_{k=1..n} (-1)^k*A000002(2*k), A000002 = Kolakoski
 *            sequence (a(1)=1, a(2)=2, a(3)=2)
 * Range:     i8 n <= 71, i16 n <= 71, i32 n <= 71, i64 n <= 71, i128 n <= 71,
 *            big any n
 * Validated: partial, pass, 71 terms through n = 71 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static unsigned char *A000002_buf = NULL;
static uint64_t A000002_cap = 0;
static uint64_t A000002_len = 0;
static uint64_t A000002_run = 0;

static int A000002_ensure(uint64_t need)
{
    if (need + 3 > A000002_cap) {
        uint64_t nc = A000002_cap ? A000002_cap : 64;
        unsigned char *nb;
        while (nc < need + 3) nc *= 2;
        nb = (unsigned char *)realloc(A000002_buf, (size_t)nc);
        if (!nb) return 0;
        A000002_buf = nb;
        A000002_cap = nc;
    }
    return 1;
}

static int A000002_a(uint64_t n)
{
    if (n < 1) return 0;
    if (!A000002_ensure(n)) return 0;
    if (A000002_len == 0) {
        A000002_buf[1] = 1;
        A000002_buf[2] = 2;
        A000002_buf[3] = 2;
        A000002_len = 3;
        A000002_run = 3;
    }
    while (A000002_len < n) {
        unsigned char v = (unsigned char)((A000002_run & 1) ? 1 : 2);
        unsigned char L = A000002_buf[A000002_run];
        unsigned char k;
        if (!A000002_ensure(A000002_len + 2)) return 0;
        for (k = 0; k < L; k++)
            A000002_buf[++A000002_len] = v;
        A000002_run++;
    }
    return (int)A000002_buf[n];
}

seq_t a(idx_t n)
{
    seq_t s = 0;
    idx_t k;
    if (n < 1) return s;
    for (k = 1; k <= n; k++) {
        int v = A000002_a((uint64_t)2 * k);
        if (k & 1) s -= v;
        else s += v;
    }
    return s;
}
