/*
 * A345292  a(n) is the least k >= 0 such that A345290(k) = -n.
 * https://oeis.org/A345292
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = least k >= 0 with Sum_{bit j of k set}
 *            (-1)^(j+1)*Fib(j+2) = -n (A345290(k) = -n); computed by greedy
 *            search on top bit using contiguous subset-sum ranges
 * Range:     u8 n <= 33, u16 n <= 1596, u32 n <= 6764, u64 n <= 6764,
 *            u128 n <= 6764, big any n
 * Validated: full, pass, 6765 terms through n = 6764 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>

static bool A345292_inited = false;
static __int128 A345292_w[122];
static __int128 A345292_lo[123];
static __int128 A345292_hi[123];

static void A345292_init(void)
{
    if (A345292_inited) return;
    __int128 f0 = 0, f1 = 1; /* Fib(j), Fib(j+1) */
    /* want Fib(j+2) for j = 0.. */
    __int128 fa = 1, fb = 2; /* Fib(2), Fib(3) */
    (void)f0; (void)f1;
    A345292_lo[0] = 0;
    A345292_hi[0] = 0;
    for (int j = 0; j < 122; ++j) {
        __int128 wt = fa;
        if ((j & 1) == 0) wt = -wt;
        A345292_w[j] = wt;
        A345292_lo[j + 1] = A345292_lo[j];
        A345292_hi[j + 1] = A345292_hi[j];
        if (wt < 0) A345292_lo[j + 1] += wt;
        else A345292_hi[j + 1] += wt;
        __int128 nx = fa + fb;
        fa = fb;
        fb = nx;
    }
    A345292_inited = true;
}

seq_t a(idx_t n)
{
    A345292_init();
    __int128 t = -(__int128)n;
    seq_t res = 0;
    int limit = 122;
    while (t != 0) {
        int found = -1;
        for (int m = 0; m < limit; ++m) {
            if (A345292_lo[m + 1] <= t && t <= A345292_hi[m + 1]) {
                found = m;
                break;
            }
        }
        if (found < 0) break;
        res += ((seq_t)1) << found;
        t -= A345292_w[found];
        limit = found;
    }
    return res;
}
