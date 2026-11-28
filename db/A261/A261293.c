/*
 * A261293  a(n) = A065649(A065649(n)).
 * https://oeis.org/A261293
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A065649(A065649(n)); A065649(0)=0, A065649(n) = 10*(k-1)
 *            + d where d is the digit at position n of Champernowne's
 *            123456789101112... and it is the k-th occurrence of d (leading 0
 *            counted as the first 0). Computed by scanning
 * Range:     u8 n <= 192, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static uint64_t A065649_f(uint64_t n)
{
    if (n == 0)
        return 0;

    uint64_t pos = n - 1;
    uint64_t counter[10] = {1, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    uint64_t cur = 0;

    for (uint64_t num = 1;; ++num) {
        int buf[24];
        int len = 0;
        uint64_t t = num;
        while (t > 0) {
            buf[len++] = (int)(t % 10);
            t /= 10;
        }
        for (int i = len - 1; i >= 0; --i) {
            int d = buf[i];
            counter[d]++;
            if (cur == pos)
                return (counter[d] - 1) * 10 + (uint64_t)d;
            ++cur;
        }
    }
}

seq_t a(idx_t n)
{
    uint64_t m = A065649_f((uint64_t)n);
    uint64_t r = A065649_f(m);
    return (seq_t)r;
}
