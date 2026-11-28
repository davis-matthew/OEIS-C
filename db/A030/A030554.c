/*
 * A030554  Position of n-th 5 in A030548.
 * https://oeis.org/A030554
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 5 in the base-6 concatenation
 *            1,2,3,... (A030548); computed by binary search on the number N
 *            containing the n-th 5, using digit-5 counts
 * Range:     u8 n <= 28, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A030554_count5(seq_t N)
{
    /* number of digits equal to 5 in base-6 representations of 0..N */
    seq_t c = 0;
    seq_t p = 1;
    if (N == 0) return 0;
    while (1) {
        seq_t q = N / p;
        seq_t high = q / 6;
        seq_t cur = q % 6;
        c += high * p;
        if (cur == 5) c += N % p + 1;
        if (q < 6) break;
        p *= 6;
    }
    return c;
}

static seq_t A030554_digits(seq_t N)
{
    /* total number of base-6 digits in 1..N */
    seq_t total = 0;
    seq_t start = 1;
    idx_t L = 1;
    if (N == 0) return 0;
    while (1) {
        seq_t end;
        seq_t next_start_minus1;
        /* end of block = min(N, 6*start-1) */
        if (N / 6 < start) {
            end = N;
            total += (end - start + 1) * (seq_t)L;
            break;
        }
        next_start_minus1 = start * 6 - 1;
        end = next_start_minus1;
        total += (end - start + 1) * (seq_t)L;
        start *= 6;
        ++L;
    }
    return total;
}

seq_t a(idx_t n)
{
    seq_t nn = (seq_t)n;
    seq_t lo = 1, hi = nn * 6;
    if (n == 0) return 0;
    while (lo < hi) {
        seq_t mid = lo + (hi - lo) / 2;
        if (A030554_count5(mid) >= nn) hi = mid;
        else lo = mid + 1;
    }
    seq_t N = lo;
    seq_t k = nn - A030554_count5(N - 1);
    uint8_t buf[300];
    int len = 0;
    seq_t t = N;
    while (t > 0) {
        buf[len++] = (uint8_t)(t % 6);
        t /= 6;
    }
    /* buf[len-1] is most significant digit */
    int idx = 0;
    for (int i = len - 1; i >= 0; --i) {
        if (buf[i] == 5) {
            if (k == 1) break;
            --k;
        }
        ++idx;
    }
    return A030554_digits(N - 1) + (seq_t)(idx + 1);
}
