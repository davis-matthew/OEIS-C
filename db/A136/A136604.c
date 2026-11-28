/*
 * A136604  Partial sums of A066957.
 * https://oeis.org/A136604
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = Sum_{k=0..n} A066957(k), i.e. the number of the 2*3^8
 *            signed digit expressions on 123456789 whose value lies in [0,
 *            n]; computed by brute-force enumeration
 * Range:     u8 n <= 7, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    long long lim = (n > (idx_t)123456789) ? 123456789LL : (long long)n;
    seq_t count = 0;
    const int totalMasks = 6561;
    for (int first_sign = 0; first_sign < 2; ++first_sign) {
        const long long signFirst = first_sign ? -1LL : 1LL;
        for (int mask = 0; mask < totalMasks; ++mask) {
            long long sum = 0;
            long long num = 1;
            long long sign = signFirst;
            int m = mask;
            for (int i = 0; i < 8; ++i) {
                int choice = m % 3;
                m /= 3;
                if (choice == 0) {
                    num = num * 10 + (i + 2);
                } else {
                    sum += sign * num;
                    num = (i + 2);
                    sign = (choice == 1) ? 1LL : -1LL;
                }
            }
            sum += sign * num;
            if (sum >= 0 && sum <= lim)
                ++count;
        }
    }
    return count;
}
