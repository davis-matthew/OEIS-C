/*
 * A031319  Position of n-th 6 in A031312.
 * https://oeis.org/A031319
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 6 in the digit stream
 *            1,3,5,7,9,11,13,... (A031312); found by binary search on the odd
 *            number N holding that 6, counting 6s digit-position by
 *            digit-position
 * Range:     u8 n <= 5, u16 n <= 47, u32 n <= 47, u64 n <= 47, u128 n <= 47,
 *            big any n
 * Validated: partial, pass, 47 terms through n = 47 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* number of 6s in digits of odd numbers x with 0 <= x < N */
static seq_t A031319_count6(seq_t N)
{
    seq_t total = 0;
    seq_t pw = 10; /* 10^p, p>=1 (units digit of odd numbers is never 6) */
    while (pw / 10 < N && pw <= N) {
        seq_t P = pw * 10;
        seq_t full = N / P;
        total += full * (pw / 2);
        seq_t rem = N % P;
        seq_t lo = (seq_t)6 * pw;
        if (rem > lo) {
            seq_t hi = (seq_t)7 * pw;
            if (rem < hi) hi = rem;
            total += hi / 2 - lo / 2;
        }
        pw = P;
    }
    return total;
}

/* total digits of odd numbers < N; also returns digit length of N */
static seq_t A031319_digits_before(seq_t N, int *len)
{
    seq_t total = 0;
    seq_t lo = 1; /* 10^(d-1) */
    int d = 1;
    while (1) {
        seq_t hi = lo * 10; /* 10^d */
        if (N < hi) {
            total += (N / 2 - lo / 2) * (seq_t)d;
            break;
        }
        total += (hi / 2 - lo / 2) * (seq_t)d;
        lo = hi;
        d++;
    }
    *len = d;
    return total;
}

seq_t a(idx_t n)
{
    seq_t target = (seq_t)n;
    seq_t hi = 1;
    while (A031319_count6(hi) < target) hi *= 10;
    seq_t lo = 0;
    while (lo < hi) {
        seq_t mid = lo + (hi - lo) / 2;
        if (A031319_count6(mid + 1) >= target) hi = mid;
        else lo = mid + 1;
    }
    seq_t N = lo;
    seq_t r = target - A031319_count6(N);
    int len;
    seq_t before = A031319_digits_before(N, &len);

    unsigned char buf[80];
    seq_t t = N;
    for (int i = len - 1; i >= 0; i--) {
        buf[i] = (unsigned char)(int)(t % 10);
        t /= 10;
    }
    int idx = 0;
    long long rr = (long long)r;
    for (int i = 0; i < len; i++) {
        if (buf[i] == 6) {
            rr--;
            if (rr == 0) { idx = i; break; }
        }
    }
    return before + (seq_t)idx + 1;
}
