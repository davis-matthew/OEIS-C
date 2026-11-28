/*
 * A031078  Position of n-th 1 in A031076.
 * https://oeis.org/A031078
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of n-th digit 1 in the base-9 Champernowne
 *            string A031076; found by binary search on the number M
 *            containing it, counting digit 1s by place value
 * Range:     u8 n <= 28, u16 n <= 50, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 50 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A031078_ones(seq_t M)
{
    seq_t cnt = 0;
    seq_t w = 1;
    while (w <= M) {
        seq_t high = M / (w * 9);
        seq_t cur = (M / w) % 9;
        seq_t low = M % w;
        cnt += high * w;
        if (cur > 1) cnt += w;
        else if (cur == 1) cnt += low + 1;
        w *= 9;
    }
    return cnt;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    seq_t N = (seq_t)n;
    seq_t lo = 1, hi = 9 * N;
    while (lo < hi) {
        seq_t mid = lo + (hi - lo) / 2;
        if (A031078_ones(mid) >= N) hi = mid;
        else lo = mid + 1;
    }
    seq_t M = lo;
    seq_t j = N - A031078_ones(M - 1);   /* j-th one inside M, j >= 1 */

    unsigned char d[200];
    int len = 0;
    seq_t t = M;
    while (t > 0) {
        d[len++] = (unsigned char)(long long)(t % 9);
        t /= 9;
    }
    /* digits before M */
    seq_t pos = 0;
    seq_t pw = 1;
    for (int L = 1; L < len; ++L) {
        pos += (seq_t)8 * pw * (seq_t)L;
        pw *= 9;
    }
    pos += (M - pw) * (seq_t)len;
    /* d[len-1] is the most significant digit */
    for (int i = len - 1; i >= 0; --i) {
        if (d[i] == 1) {
            if (j == 1) {
                return pos + (seq_t)(len - i);
            }
            --j;
        }
    }
    return 0;
}
