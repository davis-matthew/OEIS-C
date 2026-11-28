/*
 * A031316  Position of n-th 3 in A031312.
 * https://oeis.org/A031316
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 3 in the concatenation of the
 *            odd numbers 1,3,5,7,9,11,13,... (A031312). Method: binary search
 *            for the odd number X containing the n-th 3, using a closed-form
 *            count of 3s in the odd numbers up to X, then add the digits
 *            before X and the offset inside X
 * Range:     u8 n <= 24, u16 n <= 50, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 50 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* Number of digit 3s written in the odd numbers 1..X. */
static seq_t A031316_count3(seq_t X)
{
    seq_t res = (X + 7) / 10; /* units digit is 3 */
    seq_t pw = 10;
    while (pw <= X) {
        seq_t p10 = pw * 10;
        seq_t high = X / p10;
        seq_t cur = (X / pw) % 10;
        seq_t low = X % pw;
        res += high * (pw / 2);
        if (cur > 3) res += pw / 2;
        else if (cur == 3) res += (low + 1) / 2;
        pw = p10;
    }
    return res;
}

seq_t a(idx_t n)
{
    seq_t N = (seq_t)n;
    seq_t lo = 1, hi = N * 10 + 10;
    while (lo < hi) {
        seq_t mid = lo + (hi - lo) / 2;
        if (A031316_count3(mid) >= N) hi = mid;
        else lo = mid + 1;
    }
    seq_t X = lo;
    seq_t k = N - A031316_count3(X - 1); /* k-th 3 inside X, from the left, 1-based */

    unsigned char buf[80];
    int len = 0;
    seq_t t = X;
    while (t > 0) {
        buf[len++] = (unsigned char)(int)(t % 10);
        t /= 10;
    }
    /* buf is least significant first; find k-th 3 from the left */
    long long kk = (long long)k;
    int idx = 0;
    for (int i = len - 1; i >= 0; --i) {
        if (buf[i] == 3) {
            kk--;
            if (kk == 0) { idx = len - i; break; }
        }
    }

    /* digits written by odd numbers with fewer digits than X */
    seq_t total = 0;
    seq_t pw = 1;
    for (int d = 1; d < len; ++d) {
        seq_t cnt = (d == 1) ? (seq_t)5 : (seq_t)45 * (pw / 10);
        total += cnt * (seq_t)d;
        pw *= 10;
    }
    /* pw = 10^(len-1) */
    seq_t before = (X - 1) / 2;
    if (len >= 2) before -= pw / 2;
    total += before * (seq_t)len;
    return total + (seq_t)idx;
}
