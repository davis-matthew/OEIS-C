/*
 * A175057  a(n) = decimal equivalent of {A175054(n) written in binary, and
 *          each run of 0's reduced in length by one digit}.
 * https://oeis.org/A175057
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, nonn
 * Formula:   a(n) = A175054(n) in binary with each run of 0's shortened by
 *            one digit. Computed by unranking the n-th binary string (leading
 *            1) with no isolated 0-run, using a small DP over states {last=1,
 *            zero-run=1, zero-run>=2}
 * Range:     u8 n <= 149, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A175057_sadd(uint64_t x, uint64_t y)
{
    uint64_t s = x + y;
    return (s < x) ? UINT64_MAX : s;
}

seq_t a(idx_t n)
{
    enum { MAXL = 400 };
    static uint64_t cnt[MAXL][3];   /* 0: last bit 1, 1: zero-run of 1, 2: zero-run >= 2 */
    static int init = 0;
    if (!init) {
        cnt[0][0] = 1; cnt[0][1] = 0; cnt[0][2] = 1;
        for (int r = 1; r < MAXL; r++) {
            cnt[r][0] = A175057_sadd(cnt[r-1][0], cnt[r-1][1]);
            cnt[r][1] = cnt[r-1][2];
            cnt[r][2] = A175057_sadd(cnt[r-1][0], cnt[r-1][2]);
        }
        init = 1;
    }
    if (n == 0) return 0;

    uint64_t k = n;
    int L = 1;
    for (;; L++) {
        uint64_t c = cnt[L-1][0];
        if (k <= c) break;
        k -= c;
    }

    seq_t res = 1;
    int state = 0;
    for (int r = L - 1; r >= 1; r--) {
        int next0 = (state == 0) ? 1 : 2;
        uint64_t c0 = cnt[r-1][next0];
        if (k <= c0) {
            /* append 0 */
            if (state != 0) res = res * 2;   /* first 0 of a run is dropped */
            state = next0;
        } else {
            k -= c0;
            res = res * 2 + 1;
            state = 0;
        }
    }
    return res;
}
