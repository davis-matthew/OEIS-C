/*
 * A284691  Numbers of the form (10^c-1)*the product any two (not necessarily
 *          distinct) terms of A074992.
 * https://oeis.org/A284691
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th smallest distinct value of
 *            (10^c-1)*A074992(i)*A074992(j), c>=1, i,j>=0,
 *            A074992(k)=(10^(2k)+10^k+1)/3; computed by enumerating
 *            candidates by digit length (c+2i+2j digits), sorting,
 *            deduplicating
 * Range:     u8 n <= 2, u16 n <= 9, u32 n <= 31, u64 n <= 31, u128 n <= 31,
 *            big any n
 * Validated: partial, pass, 31 terms through n = 31 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include "../utils/mem.h"

static bool mulchk_A284691(seq_t x, seq_t y, seq_t *r)
{
    seq_t p;
    if (x == 0 || y == 0) { *r = 0; return true; }
    p = (seq_t)(x * y);
    if ((seq_t)(p / y) != x) return false;
    *r = p;
    return true;
}

static void sort_A284691(seq_t *v, long long n)
{
    long long gap, i, j;
    for (gap = n / 2; gap > 0; gap /= 2)
    {
        for (i = gap; i < n; i++)
        {
            seq_t t = v[i];
            for (j = i; j >= gap && v[j - gap] > t; j -= gap)
                v[j] = v[j - gap];
            v[j] = t;
        }
    }
}

seq_t a(idx_t n)
{
    long long D, c, i, j;
    long long N = (long long)n;
    for (D = 1;; D++)
    {
        long long cnt = 0;
        for (c = 1; c <= D; c++)
            for (i = 0; c + 4 * i <= D; i++)
                for (j = i; c + 2 * i + 2 * j <= D; j++)
                    cnt++;
        if (cnt < N) continue;

        /* powers of 10 and A074992 values, with overflow flags */
        long long K = D + 1;
        seq_t *P = mem_new(seq_t, K + 1);
        bool *pok = (bool *)mem_new(unsigned char, K + 1);
        seq_t *A = mem_new(seq_t, K + 1);
        bool *aok = (bool *)mem_new(unsigned char, K + 1);
        long long k;
        P[0] = 1; pok[0] = true;
        for (k = 1; k <= K; k++)
        {
            pok[k] = false;
            if (pok[k - 1])
            {
                seq_t r;
                if (mulchk_A284691(P[k - 1], 10, &r)) { P[k] = r; pok[k] = true; }
            }
        }
        for (k = 0; k <= K; k++)
        {
            aok[k] = false;
            if (2 * k <= K && pok[2 * k])
            {
                A[k] = (P[2 * k] + P[k] + 1) / 3;
                aok[k] = true;
            }
        }

        seq_t *vals = mem_new(seq_t, cnt + 1);
        long long m = 0;
        for (c = 1; c <= D; c++)
        {
            if (!pok[c]) continue;
            seq_t f = P[c] - 1;
            for (i = 0; c + 4 * i <= D; i++)
            {
                if (!aok[i]) continue;
                for (j = i; c + 2 * i + 2 * j <= D; j++)
                {
                    seq_t p, q;
                    if (!aok[j]) continue;
                    if (!mulchk_A284691(A[i], A[j], &p)) continue;
                    if (!mulchk_A284691(f, p, &q)) continue;
                    vals[m++] = q;
                }
            }
        }
        sort_A284691(vals, m);
        long long u = 0;
        for (k = 0; k < m; k++)
            if (u == 0 || vals[k] != vals[u - 1])
                vals[u++] = vals[k];
        bool done = (u >= N);
        seq_t res = 0;
        if (done) res = vals[N - 1];
        mem_free(vals);
        mem_free(P);
        mem_free(pok);
        mem_free(A);
        mem_free(aok);
        if (done) return res;
    }
}
