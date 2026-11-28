/*
 * A143671  Number of terms in A144688 of length n.
 * https://oeis.org/A143671
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = number of terms of A144688 with exactly n digits;
 *            computed by DFS over prefixes tracking residues mod 1..27
 * Range:     u8 n <= 3, u16 n <= 75, u32 n <= 75, u64 n <= 75, u128 n <= 75,
 *            big any n
 * Validated: partial, pass, 75 terms through n = 75 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

#define A143671_MAXL 27

static uint64_t A143671_cnt[A143671_MAXL + 2];
static bool A143671_done = false;

static void A143671_rec(int len, const int *r)
{
    A143671_cnt[len]++;
    if (len >= A143671_MAXL) return;
    int nl = len + 1;
    for (int d = 0; d < 10; ++d)
    {
        if ((10 * r[nl] + d) % nl != 0) continue;
        int nr[A143671_MAXL + 2];
        for (int L = 1; L <= A143671_MAXL; ++L)
            nr[L] = (10 * r[L] + d) % L;
        A143671_rec(nl, nr);
    }
}

seq_t a(idx_t n)
{
    if (!A143671_done)
    {
        A143671_done = true;
        /* single-digit numbers 0..9 */
        A143671_cnt[1] = 1; /* the number 0 */
        for (int d = 1; d <= 9; ++d)
        {
            int r[A143671_MAXL + 2];
            r[0] = 0;
            for (int L = 1; L <= A143671_MAXL; ++L)
                r[L] = d % L;
            A143671_rec(1, r);
        }
    }
    if (n < 1 || n > A143671_MAXL) return (seq_t)0;
    return (seq_t)A143671_cnt[(int)n];
}
