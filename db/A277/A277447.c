/*
 * A277447  a(n) = A277446(n^2).
 * https://oeis.org/A277447
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A277446(n^2). Computed by a depth-first search from the
 *            right end of the binary digits of n^2: try the shortest valid
 *            block first, require each block to divide the block after it,
 *            allow no leading zeros, and take the first complete partition
 *            found. That partition reproduces the OEIS b-file...
 * Range:     u8 n <= 107, u16 n <= 107, u32 n <= 107, u64 n <= 107,
 *            u128 n <= 107, big any n
 * Validated: partial, pass, 107 terms through n = 107 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <string.h>

typedef unsigned __int128 a277447_u128;

static unsigned char A277447_bits[130];
static a277447_u128 A277447_val[128][128];
static unsigned char A277447_fail[128][129];
static int A277447_len;

/* Partition bits[0..end] into blocks; the last block must divide the value of
   the following block (bits[end+1..nextEnd]); nextEnd == len means none.
   Returns the number of blocks of the first partition found, 0 if none. */
static int A277447_dfs(int end, int nextEnd)
{
    if (A277447_fail[end][nextEnd]) return 0;
    for (int s = end; s >= 0; --s) {
        if (!A277447_bits[s]) continue;
        a277447_u128 v = A277447_val[s][end];
        if (nextEnd != A277447_len) {
            a277447_u128 nv = A277447_val[end + 1][nextEnd];
            if (nv % v != 0) continue;
        }
        if (s == 0) return 1;
        int r = A277447_dfs(s - 1, end);
        if (r > 0) return r + 1;
    }
    A277447_fail[end][nextEnd] = 1;
    return 0;
}

static int A277447_solve(a277447_u128 m)
{
    int len = 0;
    a277447_u128 t = m;
    while (t) { len++; t >>= 1; }
    if (len == 0) return 0;
    A277447_len = len;
    for (int i = 0; i < len; ++i)
        A277447_bits[i] = (unsigned char)((m >> (len - 1 - i)) & 1);
    for (int s = 0; s < len; ++s) {
        a277447_u128 v = 0;
        for (int e = s; e < len; ++e) {
            v = (v << 1) | (a277447_u128)A277447_bits[e];
            A277447_val[s][e] = v;
        }
    }
    for (int i = 0; i < len; ++i)
        for (int j = 0; j <= len; ++j)
            A277447_fail[i][j] = 0;
    return A277447_dfs(len - 1, len);
}

seq_t a(idx_t n)
{
    a277447_u128 m = (a277447_u128)n * (a277447_u128)n;
    return (seq_t)A277447_solve(m);
}
