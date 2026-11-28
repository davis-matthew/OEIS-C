/*
 * A093816  Duplicate of A093469.
 * https://oeis.org/A093816
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = A093469(n); count of 6x6 binary matrices with n ones up
 *            to the 288-element group, by Burnside's lemma
 * Range:     i8 none, i16 n <= 3, i32 n <= 12, i64 n <= 12, i128 n <= 12,
 *            big any n
 * Validated: partial, pass, 13 terms through n = 12 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>

static int A093469_apply_perm(int idx, int kr, int kc, bool v, bool h, bool d)
{
    int r = idx / 6;
    int c = idx % 6;
    if (kr) r = (r + kr) % 6;
    if (kc) c = (c + kc) % 6;
    if (v)  c = 5 - c;
    if (h)  r = 5 - r;
    if (d) {
        int t = r; r = c; c = t;
    }
    return r * 6 + c;
}

static seq_t A093469_cache[37];
static bool A093469_ready = false;

static void A093469_compute(void)
{
    const int N = 36;
    seq_t tot[37];
    for (int w = 0; w <= N; ++w) tot[w] = 0;

    for (int kr = 0; kr < 6; ++kr)
    for (int kc = 0; kc < 6; ++kc)
    for (int vb = 0; vb < 2; ++vb)
    for (int hb = 0; hb < 2; ++hb)
    for (int db = 0; db < 2; ++db)
    {
        int orbit_sz[37];
        bool seen[36];
        for (int i = 0; i <= N; ++i) orbit_sz[i] = 0;
        for (int i = 0; i < N; ++i) seen[i] = false;

        for (int i = 0; i < N; ++i)
        {
            if (!seen[i])
            {
                int cur = i;
                int len = 0;
                do
                {
                    seen[cur] = true;
                    cur = A093469_apply_perm(cur, kr, kc, vb, hb, db);
                    ++len;
                } while (cur != i);
                ++orbit_sz[len];
            }
        }

        seq_t ways[37];
        for (int w = 0; w <= N; ++w) ways[w] = 0;
        ways[0] = 1;

        for (int s = 1; s <= N; ++s)
        {
            int cnt = orbit_sz[s];
            if (cnt == 0) continue;
            for (int k = 0; k < cnt; ++k)
            {
                for (int w = N; w >= s; --w)
                {
                    ways[w] += ways[w - s];
                }
            }
        }

        for (int w = 0; w <= N; ++w) tot[w] += ways[w];
    }

    for (int w = 0; w <= N; ++w) A093469_cache[w] = tot[w] / 288;

    A093469_ready = true;
}

seq_t a(idx_t n)
{
    if (n > 36) return 0;
    if (!A093469_ready) A093469_compute();
    return A093469_cache[(int)n];
}
