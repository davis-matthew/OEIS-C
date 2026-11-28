/*
 * A395896  Number of k < m^2 such that both rad(k) and rad(k+1) divide m,
 *          where rad = A007947 and m = A019565(n).
 * https://oeis.org/A395896
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = #{1 <= k < m^2 : rad(k) | m and rad(k+1) | m}, m =
 *            A019565(n); computed by DFS over the m-smooth numbers x < m^2,
 *            testing whether x+1 is m-smooth (a(n) = 0 for even n, since then
 *            m is odd and one of k, k+1 is even)
 * Range:     u8 n <= 12, u16 n <= 62, u32 n <= 2048, u64 n <= 2048,
 *            u128 n <= 2048, big n <= 1466
 * Validated: full, timeout, 1467 terms through n = 1466 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static const uint32_t A395896_pr[64] = {
    2, 3, 5, 7, 11, 13, 17, 19,
    23, 29, 31, 37, 41, 43, 47, 53,
    59, 61, 67, 71, 73, 79, 83, 89,
    97, 101, 103, 107, 109, 113, 127, 131,
    137, 139, 149, 151, 157, 163, 167, 173,
    179, 181, 191, 193, 197, 199, 211, 223,
    227, 229, 233, 239, 241, 251, 257, 263,
    269, 271, 277, 281, 283, 293, 307, 311
};

static uint32_t A395896_ps[64];
static int A395896_np;
static seq_t A395896_L;
static seq_t A395896_cnt;

static int A395896_smooth(seq_t y) {
    for (int i = 0; i < A395896_np; i++) {
        seq_t p = (seq_t)A395896_ps[i];
        while (y % p == 0) y /= p;
    }
    return y == 1;
}

static void A395896_dfs(int start, seq_t cur) {
    for (int j = start; j < A395896_np; j++) {
        seq_t p = (seq_t)A395896_ps[j];
        if (cur > A395896_L / p) continue;
        seq_t nx = cur * p;
        if (nx < A395896_L && A395896_smooth(nx + 1)) A395896_cnt++;
        A395896_dfs(j, nx);
    }
}

seq_t a(idx_t n) {
    if ((n & 1) == 0) return 0;
    seq_t m = 1;
    A395896_np = 0;
    for (int b = 0; b < 64; b++) {
        if ((n >> b) & 1) {
            A395896_ps[A395896_np++] = A395896_pr[b];
            m *= (seq_t)A395896_pr[b];
        }
    }
    A395896_L = m * m;
    A395896_cnt = 0;
    /* x = 1 */
    if (A395896_smooth(2)) A395896_cnt++;
    A395896_dfs(0, 1);
    return A395896_cnt;
}
