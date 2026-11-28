/*
 * A082347  Permutation of natural numbers induced by the Catalan bijection
 *          gma082347 acting on the parenthesizations encoded by
 *          A014486/A063171.
 * https://oeis.org/A082347
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A080300(gma082347(A014486(n))): unrank the n-th totally
 *            balanced word (A014486 order), view it as w = (L)R, apply
 *            f((L)R) = ( h(R) ) f(L), f(empty) = empty, h((A)B) = ( h(B) ) A,
 *            h(empty) = empty, and return the global rank of the result (0
 *            for the empty word, words of size k occupy ranks...
 * Range:     u8 n <= 69, u16 n <= 69, u32 n <= 69, u64 n <= 69, u128 n <= 69,
 *            big any n
 * Validated: partial, pass, 70 terms through n = 69 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>

static unsigned long long g_cnt[135][136];
static int g_cnt_init = 0;

static void init_cnt(void)
{
    int rem, b;
    if (g_cnt_init) return;
    memset(g_cnt, 0, sizeof(g_cnt));
    g_cnt[0][0] = 1;
    for (rem = 1; rem < 134; ++rem) {
        for (b = 0; b <= rem; ++b) {
            unsigned long long v = 0;
            if (b + 1 <= rem - 1) v += g_cnt[rem - 1][b + 1];
            if (b > 0) v += g_cnt[rem - 1][b - 1];
            g_cnt[rem][b] = v;
        }
    }
    g_cnt_init = 1;
}

static char g_in[300];
static char g_out[300];
static int g_op;

static int match_at(int i)
{
    int d = 0;
    for (;; ++i) {
        if (g_in[i] == '(') ++d; else --d;
        if (d == 0) return i;
    }
}

static void h_rec(int l, int r)
{
    int m, i;
    if (l >= r) return;
    m = match_at(l);
    g_out[g_op++] = '(';
    h_rec(m + 1, r);
    g_out[g_op++] = ')';
    for (i = l + 1; i < m; ++i) g_out[g_op++] = g_in[i];
}

static void f_rec(int l, int r)
{
    int m;
    if (l >= r) return;
    m = match_at(l);
    g_out[g_op++] = '(';
    h_rec(m + 1, r);
    g_out[g_op++] = ')';
    f_rec(l + 1, m);
}

seq_t a(idx_t n)
{
    unsigned k, len, pos;
    idx_t cum = 1, r;
    int bal;
    unsigned long long rank;

    if (n == 0) return (seq_t)0;
    init_cnt();

    /* find size k: words of size k have indices cum .. cum + C(k) - 1 */
    k = 1;
    for (;;) {
        idx_t cat = (idx_t)g_cnt[2 * k][0];
        if (cum + cat > n) break;
        cum += cat;
        ++k;
    }
    r = n - cum;
    len = 2 * k;

    /* unrank in increasing binary order ('(' = 1, ')' = 0) */
    bal = 0;
    for (pos = 0; pos < len; ++pos) {
        unsigned rem = len - pos;
        unsigned long long c0 = 0;
        if (bal > 0) c0 = g_cnt[rem - 1][bal - 1];
        if ((unsigned long long)r < c0) {
            g_in[pos] = ')';
            --bal;
        } else {
            r -= (idx_t)c0;
            g_in[pos] = '(';
            ++bal;
        }
    }

    g_op = 0;
    f_rec(0, (int)len);

    /* rank the result within size k */
    rank = 0;
    bal = 0;
    for (pos = 0; pos < len; ++pos) {
        unsigned rem = len - pos;
        if (g_out[pos] == '(') {
            if (bal > 0) rank += g_cnt[rem - 1][bal - 1];
            ++bal;
        } else {
            --bal;
        }
    }
    return (seq_t)cum + (seq_t)rank;
}
