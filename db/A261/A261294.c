/*
 * A261294  a(n) = A065650(A065650(n)).
 * https://oeis.org/A261294
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(n) = A065650(A065650(n)); A065650(m) is found by scanning
 *            Champernowne's digit string 123456789101112... for the needed
 *            occurrence of digit m mod 10
 * Range:     u8 n <= 211, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static seq_t A065650_a(seq_t mm)
{
    if (mm == 0)
        return (seq_t)0;

    int d = (int)(long long)(mm % 10);
    uint64_t h = (uint64_t)(long long)(mm / 10);
    uint64_t k = (d == 0) ? h : h + 1;

    uint64_t cnt = 0;
    uint64_t pos = 0;
    for (uint64_t num = 1;; ++num) {
        char buf[24];
        int len = 0;
        uint64_t t = num;
        while (t > 0) {
            buf[len++] = (char)(t % 10);
            t /= 10;
        }
        for (int i = len - 1; i >= 0; --i) {
            ++pos;
            if (buf[i] == d) {
                ++cnt;
                if (cnt == k)
                    return (seq_t)pos;
            }
        }
    }
}

seq_t a(idx_t n)
{
    return A065650_a(A065650_a((seq_t)n));
}
