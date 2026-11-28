/*
 * A272216  Exponent of the power of 2 that divides A272215(n).
 * https://oeis.org/A272216
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = exponent of the largest power of 2 dividing A272215(n),
 *            i.e. the max of v2(m) over digit permutations m of n (no leading
 *            zero); found by search
 * Range:     u8 n <= 124, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   ctz_seq_to_i32
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/ctz_seq_to_i32.h"

static void A272216_permute(int pos, seq_t cur, int len,
                            unsigned short *cnt, int *best_exp)
{
    if (pos == len) {
        int e = ctz_seq_to_i32(cur);
        if (e > *best_exp) *best_exp = e;
        return;
    }
    for (int d = 0; d < 10; d++) {
        if (cnt[d] == 0) continue;
        if (pos == 0 && d == 0 && len > 1) continue;
        cnt[d]--;
        A272216_permute(pos + 1, cur * 10 + d, len, cnt, best_exp);
        cnt[d]++;
    }
}

seq_t a(idx_t n)
{
    int len = 0;
    unsigned short cnt[10] = {0};
    idx_t tmp = n;
    if (tmp == 0) {
        cnt[0] = 1;
        len = 1;
    } else {
        while (tmp > 0) {
            cnt[tmp % 10]++;
            len++;
            tmp /= 10;
        }
    }
    int best_exp = -1;
    A272216_permute(0, 0, len, cnt, &best_exp);
    if (best_exp < 0) best_exp = 0;
    return (seq_t)best_exp;
}
