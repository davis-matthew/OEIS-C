/*
 * A340581  Irregular triangle read by rows in which row n has length
 *          A014153(n-1) and every column k lists the positive integers
 *          A000027, n >= 1, k >= 1.
 * https://oeis.org/A340581
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   row n lists v = n, n-1, ..., 1, with v repeated A000070(n-v)
 *            times (A000070(m) = Sum_{j=0..m} A000041(j)); row length =
 *            Sum_{m=0..n-1} A000070(m) = A014153(n-1)
 * Range:     u8 n <= 96, u16 n <= 96, u32 n <= 96, u64 n <= 96, u128 n <= 96,
 *            big any n
 * Validated: partial, pass, 96 terms through n = 96 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

#define A340581_MAXR 320

typedef unsigned __int128 A340581_u128;

static A340581_u128 A340581_S[A340581_MAXR + 1];
static A340581_u128 A340581_L[A340581_MAXR + 2];
static bool A340581_init = false;

static void A340581_setup(void)
{
    A340581_u128 p[A340581_MAXR + 1];
    int i, j;
    for (i = 0; i <= A340581_MAXR; i++) p[i] = 0;
    p[0] = 1;
    for (j = 1; j <= A340581_MAXR; j++)
        for (i = j; i <= A340581_MAXR; i++)
            p[i] += p[i - j];
    A340581_u128 s = 0;
    for (i = 0; i <= A340581_MAXR; i++) {
        s += p[i];
        A340581_S[i] = s;
    }
    A340581_L[0] = 0;
    for (i = 1; i <= A340581_MAXR + 1; i++)
        A340581_L[i] = A340581_L[i - 1] + A340581_S[i - 1];
    A340581_init = true;
}

seq_t a(idx_t n)
{
    if (!A340581_init) A340581_setup();
    A340581_u128 off = (A340581_u128)n - 1;
    int r = 1;
    while (r < A340581_MAXR) {
        A340581_u128 len = A340581_L[r];
        if (off < len) break;
        off -= len;
        r++;
    }
    for (int v = r; v >= 1; v--) {
        A340581_u128 cnt = A340581_S[r - v];
        if (off < cnt) return (seq_t)v;
        off -= cnt;
    }
    return (seq_t)1;
}
