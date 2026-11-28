/*
 * A237661  Indices of records in A237660.
 * https://oeis.org/A237661
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = smallest k such that A237660(k) is a record, i.e. records
 *            of A237660 occur at values m_j=(4^j-1)/3 (j>=2), first reached
 *            at f(j)=least k!=m_j whose Collatz trajectory passes through m_j
 *            (found by backward tree search); a(n)=n-th j with f(j) < f(i)
 *            for all i>j. Search-based
 * Range:     u8 n <= 2, u16 n <= 7, u32 n <= 14, u64 n <= 15, u128 n <= 15,
 *            big any n
 * Validated: partial, pass, 15 terms through n = 15 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/mem.h"

static seq_t g_m, g_best;
static bool g_have;

static void A237661_dfs(seq_t x)
{
    seq_t y = x * 2;
    if (y / 2 == x && y / 8 <= g_m) {
        if (y != g_m && (!g_have || y < g_best)) { g_best = y; g_have = true; }
        A237661_dfs(y);
    }
    if (x % 6 == 4) {
        y = (x - 1) / 3;
        if (y > 1) {
            if (y != g_m && (!g_have || y < g_best)) { g_best = y; g_have = true; }
            A237661_dfs(y);
        }
    }
}

static seq_t A237661_f(seq_t m)
{
    g_m = m;
    g_have = false;
    g_best = m * 2;
    A237661_dfs(m);
    return g_best;
}

seq_t a(idx_t n)
{
    enum { JMAX = 200 };
    seq_t *ms = mem_new(seq_t, JMAX + 2);
    seq_t *fv = mem_new(seq_t, JMAX + 2);
    unsigned char have[JMAX + 2];
    unsigned char mok[JMAX + 2];
    int i;
    for (i = 0; i < JMAX + 2; i++) { have[i] = 0; mok[i] = 0; }

    /* m_j = (4^j-1)/3 */
    ms[1] = (seq_t)1;
    mok[1] = 1;
    for (i = 1; i < JMAX; i++) {
        seq_t t = ms[i] * 4 + 1;
        if ((t - 1) / 4 != ms[i]) break;
        ms[i + 1] = t;
        mok[i + 1] = 1;
    }

    seq_t result = (seq_t)0;
    idx_t count = 0;
    int j;
    for (j = 2; j < JMAX && mok[j]; j++) {
        if (!have[j]) { fv[j] = A237661_f(ms[j]); have[j] = 1; }
        bool rec = true;
        int k;
        for (k = j + 1; k < JMAX && mok[k]; k++) {
            if (ms[k] / 16 > fv[j]) break;
            if (!have[k]) { fv[k] = A237661_f(ms[k]); have[k] = 1; }
            if (fv[k] <= fv[j]) { rec = false; break; }
        }
        if (rec) {
            count++;
            if (count == n) { result = fv[j]; break; }
        }
    }
    mem_free(ms);
    mem_free(fv);
    return result;
}
