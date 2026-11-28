/*
 * A136601  Complement of A136602.
 * https://oeis.org/A136601
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th positive integer m with A066957(m) = 0, found by
 *            enumerating all 2*3^8 sign/concatenation choices of 123456789
 *            and taking the n-th gap among the achievable positive sums
 * Range:     u8 n <= 10, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static long long A136601_vals[13122];
static int A136601_cnt = 0;
static int A136601_ready = 0;

static int A136601_cmp(const void *x, const void *y)
{
    long long p = *(const long long *)x, q = *(const long long *)y;
    return (p > q) - (p < q);
}

static void A136601_init(void)
{
    long long tmp[13122];
    int t = 0;
    for (int fs = 0; fs < 2; ++fs) {
        for (int mask = 0; mask < 6561; ++mask) {
            long long sum = 0, num = 1, sign = fs ? -1 : 1;
            int m = mask;
            for (int i = 0; i < 8; ++i) {
                int c = m % 3;
                m /= 3;
                if (c == 0) {
                    num = num * 10 + (i + 2);
                } else {
                    sum += sign * num;
                    num = i + 2;
                    sign = (c == 1) ? 1 : -1;
                }
            }
            sum += sign * num;
            if (sum > 0) tmp[t++] = sum;
        }
    }
    qsort(tmp, t, sizeof(long long), A136601_cmp);
    int u = 0;
    for (int i = 0; i < t; ++i) {
        if (u == 0 || A136601_vals[u - 1] != tmp[i])
            A136601_vals[u++] = tmp[i];
    }
    A136601_cnt = u;
    A136601_ready = 1;
}

seq_t a(idx_t n)
{
    if (!A136601_ready) A136601_init();
    long long m = 1;
    idx_t count = 0;
    for (int i = 0; i < A136601_cnt; ++i) {
        long long v = A136601_vals[i];
        idx_t gap = (idx_t)(v - m);
        if (count + gap >= n)
            return (seq_t)m + (seq_t)(n - count - 1);
        count += gap;
        m = v + 1;
    }
    return (seq_t)m + (seq_t)(n - count - 1);
}
