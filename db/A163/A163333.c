/*
 * A163333  Self-inverse permutation of integers: A163327-conjugate of
 *          A163332.
 * https://oeis.org/A163333
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A163327(A163332(A163327(n))), where A163327 swaps odd-
 *            and even-positioned ternary digits (digit map on base 9:
 *            0,3,6,1,4,7,2,5,8) and A163332 complements ternary digit j (d ->
 *            2-d) when the sum of the odd digits at positions j+1, j+3, ...
 *            is odd
 * Range:     u8 n <= 80, u16 n <= 6560, u32 n <= 6560, u64 n <= 6560,
 *            u128 n <= 6560, big any n
 * Validated: full, pass, 6561 terms through n = 6560 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

static seq_t A163327_swap(seq_t n)
{
    static const int map[9] = {0, 3, 6, 1, 4, 7, 2, 5, 8};
    seq_t result = 0;
    seq_t base = 1;
    while (n > 0)
    {
        int digit = (int)(n % 9);
        result += (seq_t)map[digit] * base;
        base *= (seq_t)9;
        n /= 9;
    }
    return result;
}

static seq_t A163332_inv(seq_t n)
{
    uint8_t digits[64];
    size_t len = 0;
    seq_t temp = n;

    if (temp == 0) {
        digits[0] = 0;
        len = 1;
    } else {
        while (temp > 0) {
            digits[len++] = (uint8_t)(temp % 3);
            temp /= 3;
        }
    }

    seq_t result = 0;
    seq_t p3 = 1;
    for (size_t j = 0; j < len; ++j) {
        int parity = 0;
        for (size_t k = j + 1; k < len; k += 2) {
            if (digits[k] & 1)
                parity ^= 1;
        }
        seq_t d = (seq_t)digits[j];
        seq_t out_digit = parity ? ((seq_t)2 - d) : d;
        result += out_digit * p3;
        p3 *= 3;
    }
    return result;
}

seq_t a(idx_t n)
{
    seq_t x = A163327_swap((seq_t)n);
    x = A163332_inv(x);
    return A163327_swap(x);
}
