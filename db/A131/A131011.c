/*
 * A131011  a(n) = A121295(n) - A121263(n).
 * https://oeis.org/A131011
 *
 * Offset:    10    (a(10) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A121295(n) - A121263(n), where A121295(10) = 10 and
 *            A121295(m) = decimal digits of m read in base A121295(m-1);
 *            A121263(n) = 10_(11_(12_(..._(n-1_n)...))) (nested base
 *            interpretation). Unsigned arithmetic wraps, so the difference is
 *            exact whenever it fits
 * Range:     u8 n <= 21, u16 n <= 29, u32 n <= 39, u64 n <= 43, u128 n <= 43,
 *            big any n
 * Validated: partial, pass, 34 terms through n = 43 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static seq_t A131011_dib(idx_t num, seq_t base)
{
    int digits[24];
    int len = 0;
    if (num == 0) {
        digits[len++] = 0;
    } else {
        while (num > 0) {
            digits[len++] = (int)(num % 10);
            num /= 10;
        }
    }
    seq_t value = 0;
    for (int i = len - 1; i >= 0; --i) {
        value = value * base + (seq_t)digits[i];
    }
    return value;
}

static seq_t A131011_A121295(idx_t n)
{
    seq_t val = 10;
    for (idx_t m = 11; m <= n; ++m) {
        val = A131011_dib(m, val);
    }
    return val;
}

static seq_t A131011_A121263(idx_t n)
{
    if (n <= 10) return (seq_t)10;
    seq_t val = A131011_dib(n - 1, (seq_t)n);
    for (idx_t k = n - 2; k >= 10; --k) {
        val = A131011_dib(k, val);
    }
    return val;
}

seq_t a(idx_t n)
{
    if (n < 10) return 0;
    return A131011_A121295(n) - A131011_A121263(n);
}
