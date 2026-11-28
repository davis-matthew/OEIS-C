/*
 * A156246  a(n)=sum(k=1,n,A000002(2*k-1)).
 * https://oeis.org/A156246
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} A000002(2*k-1), where A000002 is the
 *            Kolakoski sequence
 * Range:     u8 n <= 70, u16 n <= 70, u32 n <= 70, u64 n <= 70, u128 n <= 70,
 *            big any n
 * Validated: partial, pass, 70 terms through n = 70 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static unsigned char *kol_buf = NULL;
static uint64_t kol_cap = 0;
static uint64_t kol_len = 0;
static uint64_t kol_run = 0;

static int A000002_ensure(uint64_t need)
{
    if (need + 3 > kol_cap) {
        uint64_t nc = kol_cap ? kol_cap : 64;
        unsigned char *nb;
        while (nc < need + 3) nc *= 2;
        nb = (unsigned char *)realloc(kol_buf, (size_t)nc);
        if (!nb) return 0;
        kol_buf = nb;
        kol_cap = nc;
    }
    return 1;
}

static unsigned char A000002_a(uint64_t n)
{
    if (n < 1) return 0;
    if (!A000002_ensure(n)) return 0;
    if (kol_len == 0) {
        kol_buf[1] = 1;
        kol_buf[2] = 2;
        kol_buf[3] = 2;
        kol_len = 3;
        kol_run = 3;
    }
    while (kol_len < n) {
        unsigned char v = (unsigned char)((kol_run & 1) ? 1 : 2);
        unsigned char L = kol_buf[kol_run];
        unsigned char k;
        if (!A000002_ensure(kol_len + 2)) return 0;
        for (k = 0; k < L; k++)
            kol_buf[++kol_len] = v;
        kol_run++;
    }
    return kol_buf[n];
}

seq_t a(idx_t n)
{
    seq_t s = 0;
    uint64_t k;
    if (n < 1) return (seq_t)0;
    /* extend buffer once up front */
    A000002_a((uint64_t)(2 * n - 1));
    for (k = 1; k <= (uint64_t)n; k++)
        s += (seq_t)A000002_a(2 * k - 1);
    return s;
}
