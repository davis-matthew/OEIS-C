/*
 * A236855  a(n) is the sum of digits in A239903(n).
 * https://oeis.org/A236855
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = digit sum of the n-th restricted-growth string (A239903):
 *            length-L strings start with 1, each next digit d satisfies 0 <=
 *            d <= prev+1, ordered by length then lexicographically; a(0)=0.
 *            Digit values are summed directly
 * Range:     u8 n <= 16796, u16 n <= 16796, u32 n <= 16796, u64 n <= 16796,
 *            u128 n <= 16796, big any n
 * Validated: full, pass, 16797 terms through n = 16796 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

#define A236855_R 48
#define A236855_P 110

static idx_t A236855_dp[A236855_R][A236855_P];
static int A236855_init = 0;

static idx_t A236855_sat(idx_t x, idx_t y)
{
    idx_t s = x + y;
    return (s < x) ? (idx_t)(~(idx_t)0) : s;
}

static void A236855_build(void)
{
    if (A236855_init) return;
    for (int p = 0; p < A236855_P; ++p) A236855_dp[0][p] = 1;
    for (int r = 1; r < A236855_R; ++r) {
        for (int p = 0; p + r < A236855_P - 1; ++p) {
            idx_t s = 0;
            for (int d = 0; d <= p + 1; ++d)
                s = A236855_sat(s, A236855_dp[r - 1][d]);
            A236855_dp[r][p] = s;
        }
    }
    A236855_init = 1;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    A236855_build();

    idx_t rank = n - 1;
    int L = 1;
    for (;;) {
        idx_t cnt = A236855_dp[L - 1][1];
        if (rank < cnt) break;
        rank -= cnt;
        ++L;
    }

    seq_t sum = 1;
    int prev = 1;
    for (int pos = 2; pos <= L; ++pos) {
        int rem = L - pos;
        int chosen = 0;
        for (int d = 0; d <= prev + 1; ++d) {
            idx_t sub = A236855_dp[rem][d];
            if (rank < sub) { chosen = d; break; }
            rank -= sub;
        }
        sum += (seq_t)chosen;
        prev = chosen;
    }
    return sum;
}
