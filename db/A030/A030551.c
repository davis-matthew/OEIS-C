/*
 * A030551  Position of n-th 2 in A030548.
 * https://oeis.org/A030551
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position in A030548 (base-6 concatenation of 1,2,3,...)
 *            of the n-th digit 2. Computed by binary search on the number N
 *            holding the n-th 2, using a digit-count formula
 * Range:     u8 n <= 49, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A030551_count2(seq_t M)
{
    /* number of digits equal to 2 in base-6 representations of 1..M */
    seq_t total = 0;
    seq_t pw = 1;
    while (pw <= M) {
        seq_t high = M / (pw * 6);
        seq_t cur = (M / pw) % 6;
        seq_t low = M % pw;
        total += high * pw;
        if (cur > 2) total += pw;
        else if (cur == 2) total += low + 1;
        pw *= 6;
    }
    return total;
}

static seq_t A030551_digits(seq_t M)
{
    /* total number of base-6 digits in 1..M */
    seq_t total = 0;
    seq_t start = 1;
    idx_t len = 1;
    while (start <= M) {
        seq_t end = start * 6 - 1;
        if (end > M) end = M;
        total += (end - start + 1) * (seq_t)len;
        start *= 6;
        len++;
    }
    return total;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    seq_t target = (seq_t)n;
    seq_t hi = 1;
    while (A030551_count2(hi) < target) hi *= 2;
    seq_t lo = hi / 2;
    if (lo < 1) lo = 1;
    while (lo < hi) {
        seq_t mid = lo + (hi - lo) / 2;
        if (A030551_count2(mid) >= target) hi = mid;
        else lo = mid + 1;
    }
    seq_t N = lo;
    seq_t before = A030551_count2(N - 1);
    seq_t k = target - before;

    unsigned char dg[512];
    int cnt = 0;
    seq_t t = N;
    while (t > 0) {
        dg[cnt++] = (unsigned char)(t % 6);
        t /= 6;
    }
    seq_t pos = A030551_digits(N - 1);
    seq_t seen = 0;
    for (int i = cnt - 1; i >= 0; --i) {
        pos += 1;
        if (dg[i] == 2) {
            seen += 1;
            if (seen == k) return pos;
        }
    }
    return pos;
}
