/*
 * A048225  Triangular array T read by rows: T(i,j)=b(i+1)-b(i+1-j);
 *          j=1,2,...,i; i=1,2,3,...; b=A048224.
 * https://oeis.org/A048225
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(i,j) = b(i+1) - b(i+1-j), 1<=j<=i, read by rows, where b =
 *            A048224 (b(1)=1, b(2)=4, b(n) = b(n-1) + s, s = least positive
 *            integer that is not a difference b(j)-b(k)); computed by search
 * Range:     u8 n <= 64, u16 n <= 64, u32 n <= 64, u64 n <= 64, u128 n <= 64,
 *            big any n
 * Validated: partial, pass, 64 terms through n = 64 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A048225_b = NULL;
static idx_t A048225_len = 0;
static idx_t A048225_cap = 0;
static unsigned char *A048225_flag = NULL;
static size_t A048225_fcap = 0;
static size_t A048225_step = 1;

static void A048225_setflag(size_t v)
{
    if (v >= A048225_fcap) {
        size_t nc = A048225_fcap ? A048225_fcap : 64;
        while (nc <= v) nc *= 2;
        unsigned char *p = (unsigned char *)realloc(A048225_flag, nc);
        if (!p) return;
        for (size_t k = A048225_fcap; k < nc; ++k) p[k] = 0;
        A048225_flag = p;
        A048225_fcap = nc;
    }
    A048225_flag[v] = 1;
}

static void A048225_extend(idx_t m)
{
    if (A048225_len == 0) {
        A048225_cap = 16;
        A048225_b = mem_new(seq_t, A048225_cap);
        A048225_b[0] = (seq_t)1;
        A048225_b[1] = (seq_t)4;
        A048225_len = 2;
        A048225_setflag(3);
        A048225_step = 1;
    }
    while (A048225_len < m) {
        size_t s = A048225_step;
        while (s < A048225_fcap && A048225_flag[s]) ++s;
        A048225_step = s;
        seq_t nv = A048225_b[A048225_len - 1] + (seq_t)s;
        if (A048225_len >= A048225_cap) {
            A048225_cap *= 2;
            A048225_b = mem_resize(seq_t, A048225_b, A048225_cap);
        }
        A048225_b[A048225_len] = nv;
        ++A048225_len;
        for (idx_t i = 0; i + 1 < A048225_len; ++i) {
            seq_t d = nv - A048225_b[i];
            A048225_setflag((size_t)(long long)d);
        }
    }
}

seq_t a(idx_t n)
{
    idx_t i = 1;
    while (i * (i + 1) / 2 < n) ++i;
    idx_t j = n - i * (i - 1) / 2;
    A048225_extend(i + 1);
    return A048225_b[i] - A048225_b[i - j];
}
