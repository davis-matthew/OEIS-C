/*
 * A176211  Numbers of the form Product_{m_i >= 3} A000211(m_i), possibly
 *          repeated, in natural order.
 * https://oeis.org/A176211
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th smallest value (with multiplicity) of Product
 *            A000211(m_i), over nonempty multisets {m_i}, m_i >= 3, where
 *            A000211(m) = Lucas(m)+2 = A000211(m-1)+A000211(m-2)-2,
 *            A000211(0)=4, A000211(1)=3; computed by counting multisets with
 *            product <= X (DFS) and binary-searching X
 * Range:     u8 n <= 17, u16 n <= 63, u32 n <= 63, u64 n <= 63, u128 n <= 63,
 *            big any n
 * Validated: partial, pass, 63 terms through n = 63 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

#define A176211_MAXF 400

static seq_t A176211_f[A176211_MAXF];
static int A176211_nf;

static void A176211_build(seq_t X)
{
    seq_t x = 2, y = 1;
    int m = 0;
    A176211_nf = 0;
    for (;;) {
        seq_t v = x + 2;
        if (v < x) break;
        if (m >= 3) {
            if (v > X) break;
            if (A176211_nf >= A176211_MAXF) break;
            A176211_f[A176211_nf++] = v;
        }
        seq_t t = x + y;
        if (t < y) break;
        x = y;
        y = t;
        m++;
    }
}

static void A176211_dfs(int k, seq_t R, idx_t cap, idx_t *cnt)
{
    int i;
    for (i = k; i < A176211_nf && A176211_f[i] <= R; i++) {
        (*cnt)++;
        if (*cnt >= cap) return;
        A176211_dfs(i, R / A176211_f[i], cap, cnt);
        if (*cnt >= cap) return;
    }
}

static idx_t A176211_count(seq_t X, idx_t cap)
{
    idx_t cnt = 0;
    A176211_build(X);
    A176211_dfs(0, X, cap, &cnt);
    return cnt;
}

seq_t a(idx_t n)
{
    seq_t lo = 6, hi = 6;
    while (A176211_count(hi, n) < n) {
        lo = hi + 1;
        seq_t h2 = hi * 2;
        if (h2 < hi) { hi = h2; break; }
        hi = h2;
    }
    while (lo < hi) {
        seq_t mid = lo + (hi - lo) / 2;
        if (A176211_count(mid, n) >= n) hi = mid;
        else lo = mid + 1;
    }
    return lo;
}
