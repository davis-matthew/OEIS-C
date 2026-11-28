/*
 * A156350  a(n)=sum_{k=1..n} r(k) where r(k)=A000002(k) if A000002(k+1)=1 and
 *          r(k)=0 if A000002(k+1)=2.
 * https://oeis.org/A156350
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} r(k), r(k) = A000002(k) if A000002(k+1)=1,
 *            else 0
 * Range:     u8 n <= 73, u16 n <= 73, u32 n <= 73, u64 n <= 73, u128 n <= 73,
 *            big any n
 * Validated: partial, pass, 73 terms through n = 73 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static unsigned char *A156350_buf = NULL;
static uint64_t A156350_cap = 0;
static uint64_t A156350_len = 0;
static uint64_t A156350_run = 0;

static int A156350_ensure(uint64_t need)
{
    if (need + 3 > A156350_cap) {
        uint64_t nc = A156350_cap ? A156350_cap : 64;
        unsigned char *nb;
        while (nc < need + 3) nc *= 2;
        nb = (unsigned char *)realloc(A156350_buf, (size_t)nc);
        if (!nb) return 0;
        A156350_buf = nb;
        A156350_cap = nc;
    }
    return 1;
}

static int A156350_gen(uint64_t n)
{
    if (!A156350_ensure(n)) return 0;
    if (A156350_len == 0) {
        A156350_buf[1] = 1;
        A156350_buf[2] = 2;
        A156350_buf[3] = 2;
        A156350_len = 3;
        A156350_run = 3;
    }
    while (A156350_len < n) {
        unsigned char v = (unsigned char)((A156350_run & 1) ? 1 : 2);
        unsigned char L = A156350_buf[A156350_run];
        unsigned char k;
        if (!A156350_ensure(A156350_len + 2)) return 0;
        for (k = 0; k < L; k++)
            A156350_buf[++A156350_len] = v;
        A156350_run++;
    }
    return 1;
}

seq_t a(idx_t n)
{
    uint64_t k, s = 0;
    if (n < 1) return (seq_t)0;
    if (!A156350_gen((uint64_t)n + 1)) return (seq_t)0;
    for (k = 1; k <= (uint64_t)n; k++) {
        if (A156350_buf[k + 1] == 1)
            s += A156350_buf[k];
    }
    return (seq_t)s;
}
