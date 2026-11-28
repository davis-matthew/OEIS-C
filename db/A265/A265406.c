/*
 * A265406  a(n) = index of n in A265405 and 0 if n is not present in that
 *          sequence.
 * https://oeis.org/A265406
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = index of n in A265405 (greedy search), 0 if n is absent
 *            (within the first 175 terms of A265405)
 * Range:     u8 n <= 56, u16 n <= 56, u32 n <= 56, u64 n <= 56, u128 n <= 56,
 *            big any n
 * Validated: partial, pass, 56 terms through n = 56 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

typedef unsigned __int128 a265406_u128;

static a265406_u128 A265406_blue(a265406_u128 x)
{
    int i;
    for (i = 0; i < 7; i++) {
        unsigned s = 1u << i;
        a265406_u128 m = (~(a265406_u128)0) / (((a265406_u128)1 << s) + 1);
        x ^= (x >> s) & m;
    }
    return x;
}

static a265406_u128 A265406_terms[200];
static int A265406_cnt = 0;
static a265406_u128 A265406_lo = 1;

static int A265406_used(a265406_u128 c)
{
    int i;
    for (i = 0; i < A265406_cnt; i++)
        if (A265406_terms[i] == c) return 1;
    return 0;
}

static void A265406_extend(void)
{
    a265406_u128 p, bp, c;
    if (A265406_cnt == 0) {
        A265406_terms[0] = 1;
        A265406_cnt = 1;
        A265406_lo = 2;
        return;
    }
    p = A265406_terms[A265406_cnt - 1];
    bp = A265406_blue(p);
    while (A265406_used(A265406_lo)) A265406_lo++;
    for (c = A265406_lo; ; c++) {
        if (A265406_blue(c * p) == A265406_blue(c) * bp && !A265406_used(c))
            break;
    }
    A265406_terms[A265406_cnt++] = c;
}

seq_t a(idx_t n)
{
    a265406_u128 t = (a265406_u128)n;
    int i;
    if (n < 1) return 0;
    if (A265406_cnt == 0) A265406_extend();
    for (i = 0; ; i++) {
        while (i >= A265406_cnt && A265406_cnt < 175) A265406_extend();
        if (i >= A265406_cnt) return 0;
        if (A265406_terms[i] == t) return (seq_t)(i + 1);
    }
}
