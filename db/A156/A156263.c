/*
 * A156263  a(n)=A000002(3*n-1).
 * https://oeis.org/A156263
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000002(3*n-1), where A000002 is the Kolakoski sequence
 *            (a(1)=1, a(2)=2, a(3)=2, the k-th run has length a(k)); computed
 *            by generating the Kolakoski sequence directly
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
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

static unsigned char A000002_get(uint64_t n)
{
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
    return A000002_buf[n];
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    return (seq_t)A000002_get(3 * (uint64_t)n - 1);
}
