/*
 * A193927  Numbers m such that A062039(m+1) < A062039(m).
 * https://oeis.org/A193927
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m with A062039(m+1) < A062039(m); A062039(0)=1,
 *            A062039(k+1) = A062039(k)-k if A062039(k) > k, else
 *            A062039(k)+A062039(A062039(k)). Found by a linear scan
 * Range:     u8 n <= 28, u16 n <= 3711, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *A193927_V = NULL;
static size_t A193927_vlen = 0, A193927_vcap = 0;
static idx_t *A193927_F = NULL;
static size_t A193927_flen = 0, A193927_fcap = 0;
static size_t A193927_scan = 0;

static void A193927_push(seq_t x)
{
    if (A193927_vlen == A193927_vcap) {
        size_t nc = A193927_vcap ? A193927_vcap * 2 : 1024;
        seq_t *t = mem_resize(seq_t, A193927_V, nc);
        if (!t) exit(EXIT_FAILURE);
        A193927_V = t;
        A193927_vcap = nc;
    }
    A193927_V[A193927_vlen++] = x;
}

static void A193927_extend(void)
{
    if (A193927_vlen == 0) {
        A193927_push((seq_t)1);
        return;
    }
    size_t i = A193927_vlen - 1;
    seq_t prev = A193927_V[i];
    seq_t cur;
    if (prev > (seq_t)i)
        cur = prev - (seq_t)i;
    else
        cur = prev + A193927_V[(size_t)(long long)prev];
    A193927_push(cur);
}

static void A193927_record(idx_t m)
{
    if (A193927_flen == A193927_fcap) {
        size_t nc = A193927_fcap ? A193927_fcap * 2 : 1024;
        idx_t *t = (idx_t *)realloc(A193927_F, nc * sizeof(idx_t));
        if (!t) exit(EXIT_FAILURE);
        A193927_F = t;
        A193927_fcap = nc;
    }
    A193927_F[A193927_flen++] = m;
}

seq_t a(idx_t n)
{
    while (A193927_flen < (size_t)n) {
        while (A193927_vlen <= A193927_scan + 1)
            A193927_extend();
        if (A193927_V[A193927_scan + 1] < A193927_V[A193927_scan])
            A193927_record((idx_t)A193927_scan);
        A193927_scan++;
    }
    return (seq_t)A193927_F[(size_t)(n - 1)];
}
