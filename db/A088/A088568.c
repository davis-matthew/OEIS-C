/*
 * A088568  3*n - 2*(partial sums of Kolakoski sequence A000002).
 * https://oeis.org/A088568
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, look
 * Formula:   a(n) = 3*n - 2*Sum_{k=1..n} A000002(k); Kolakoski: A000002(1)=1,
 *            A000002(2)=2, A000002(3)=2, k-th run has length A000002(k),
 *            values alternate 1,2
 * Range:     i8 n <= 10000, i16 n <= 10000, i32 n <= 10000, i64 n <= 10000,
 *            i128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static unsigned char *A088568_buf = NULL;
static uint64_t A088568_cap = 0;
static uint64_t A088568_len = 0;
static uint64_t A088568_run = 0;

static int A088568_ensure(uint64_t need)
{
    if (need + 3 > A088568_cap) {
        uint64_t nc = A088568_cap ? A088568_cap : 64;
        unsigned char *nb;
        while (nc < need + 3) nc *= 2;
        nb = (unsigned char *)realloc(A088568_buf, (size_t)nc);
        if (!nb) return 0;
        A088568_buf = nb;
        A088568_cap = nc;
    }
    return 1;
}

seq_t a(idx_t n)
{
    uint64_t i, s = 0;
    if (n < 1) return (seq_t)0;
    if (!A088568_ensure((uint64_t)n + 2)) return (seq_t)0;
    if (A088568_len == 0) {
        A088568_buf[1] = 1;
        A088568_buf[2] = 2;
        A088568_buf[3] = 2;
        A088568_len = 3;
        A088568_run = 3;
    }
    while (A088568_len < (uint64_t)n) {
        unsigned char v = (unsigned char)((A088568_run & 1) ? 1 : 2);
        unsigned char L = A088568_buf[A088568_run];
        unsigned char k;
        if (!A088568_ensure(A088568_len + 2)) return (seq_t)0;
        for (k = 0; k < L; k++)
            A088568_buf[++A088568_len] = v;
        A088568_run++;
    }
    for (i = 1; i <= (uint64_t)n; i++)
        s += A088568_buf[i];
    return (seq_t)3 * (seq_t)n - (seq_t)2 * (seq_t)s;
}
