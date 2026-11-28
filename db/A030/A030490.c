/*
 * A030490  Position of n-th 3 in A030298.
 * https://oeis.org/A030490
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (m! - 1) + k*m + p + 1, where m>=3 and k (0-based) locate
 *            the n-th 3 as the k-th permutation of 1..m in A030298's blocks
 *            (m! threes in block m), p = 0-based position of 3 in it
 * Range:     u8 n <= 52, u16 n <= 52, u32 n <= 52, u64 n <= 52, u128 n <= 52,
 *            big any n
 * Validated: partial, pass, 52 terms through n = 52 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    typedef unsigned __int128 u128;
    u128 cnt = 0;
    int m = 3;
    u128 f = 6;
    for (;;) {
        if ((u128)n <= cnt + f) break;
        cnt += f;
        ++m;
        f *= (u128)m;
    }
    u128 k = (u128)n - 1 - cnt;

    u128 fa[32];
    fa[0] = 1;
    for (int i = 1; i <= m; ++i) fa[i] = fa[i - 1] * (u128)i;

    int avail[32];
    for (int i = 0; i < m; ++i) avail[i] = i + 1;
    int len = m;
    int p = 0;
    for (int i = 0; i < m; ++i) {
        u128 ff = fa[m - 1 - i];
        int pos = (int)(k / ff);
        k %= ff;
        int el = avail[pos];
        if (el == 3) { p = i; break; }
        for (int j = pos; j + 1 < len; ++j) avail[j] = avail[j + 1];
        --len;
    }

    /* k_idx: recompute index of permutation within block */
    u128 kk = (u128)n - 1 - cnt;

    seq_t fm = 1;
    for (int i = 2; i <= m; ++i) fm = fm * (seq_t)i;

    seq_t res = fm - 1;
    res += (seq_t)(idx_t)kk * (seq_t)m;
    res += (seq_t)p + 1;
    return res;
}
