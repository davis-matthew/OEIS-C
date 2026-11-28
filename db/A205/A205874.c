/*
 * A205874  s(k)-s(j), where the pairs (k,j) are given by A205872 and A205873,
 *          and s(k) denotes the (k+1)-st Fibonacci number.
 * https://oeis.org/A205874
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = F(k+1) - F(j+1), where (j,k) is the n-th pair with j<k
 *            and F(k+1) == F(j+1) (mod 9), ordered by k then j (A205872,
 *            A205873); found by direct search using the Pisano period 24 of
 *            mod 9
 * Range:     u8 n <= 5, u16 n <= 23, u32 n <= 36, u64 n <= 36, u128 n <= 36,
 *            big any n
 * Validated: partial, pass, 36 terms through n = 36 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A205874_res(idx_t k)
{
    static int f[24];
    static int init = 0;
    if (!init) {
        f[0] = 0; f[1] = 1;
        for (int i = 2; i < 24; i++) f[i] = (f[i-1] + f[i-2]) % 9;
        init = 1;
    }
    return f[(int)((k + 1) % 24)];
}

seq_t a(idx_t n)
{
    idx_t freq[9] = {0, 0, 0, 0, 0, 0, 0, 0, 0};
    idx_t rem = n;
    idx_t K = 0, J = 0;
    for (idx_t k = 1; ; ++k) {
        int r = A205874_res(k);
        idx_t c = freq[r];
        if (rem <= c) {
            idx_t seen = 0;
            for (idx_t j = 1; j < k; ++j) {
                if (A205874_res(j) == r) {
                    ++seen;
                    if (seen == rem) { J = j; break; }
                }
            }
            K = k;
            break;
        }
        rem -= c;
        freq[r]++;
    }

    seq_t fa = 0, fb = 1;
    seq_t fj = 0, fk = 0;
    for (idx_t i = 1; i <= K + 1; ++i) {
        if (i == J + 1) fj = fb;
        if (i == K + 1) fk = fb;
        seq_t t = fa + fb;
        fa = fb;
        fb = t;
    }
    return fk - fj;
}
