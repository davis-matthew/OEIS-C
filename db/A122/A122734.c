/*
 * A122734  a(n) = A121265(n) - A121263(n).
 * https://oeis.org/A122734
 *
 * Offset:    10    (a(10) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A121265(n) - A121263(n), where A121265(10) = 10 and
 *            A121265(n) = A121265(n-1) read in base n (n > 10), and
 *            A121263(n) = 10_(11_(12_(..._(n-1_n)...))) is a nested base
 *            interpretation
 * Range:     u8 n <= 18, u16 n <= 21, u32 n <= 23, u64 n <= 26, u128 n <= 28,
 *            big any n
 * Validated: partial, pass, 21 terms through n = 30 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t A121263_decimal_in_base(idx_t num, seq_t base) {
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

static seq_t A121263_a(idx_t n) {
    if (n < 10u) return (seq_t)0;
    if (n == 10u) return (seq_t)10;
    seq_t val = A121263_decimal_in_base(n - 1u, (seq_t)n);
    for (idx_t k = n - 2u; k >= 10u; --k) {
        val = A121263_decimal_in_base(k, val);
    }
    return val;
}

static seq_t A121265_a(idx_t n) {
    if (n < 10u) return (seq_t)0;
    seq_t val = (seq_t)10;
    unsigned char *digits = NULL;
    size_t cap = 0;
    for (idx_t cur = 11; cur <= n; ++cur) {
        seq_t prev = val;
        size_t pos = 0;
        if (prev == (seq_t)0) {
            if (cap < 1) {
                unsigned char *t = (unsigned char *)realloc(digits, 8);
                if (!t) { free(digits); return (seq_t)0; }
                digits = t; cap = 8;
            }
            digits[pos++] = 0;
        } else {
            while (prev > (seq_t)0) {
                if (pos == cap) {
                    size_t nc = cap ? cap * 2 : 8;
                    unsigned char *t = (unsigned char *)realloc(digits, nc);
                    if (!t) { free(digits); return (seq_t)0; }
                    digits = t; cap = nc;
                }
                seq_t q = prev / (seq_t)10;
                seq_t d = prev - q * (seq_t)10;
                digits[pos++] = (unsigned char)(int)(long long)d;
                prev = q;
            }
        }
        seq_t result = (seq_t)0;
        for (size_t i = pos; i > 0; --i) {
            result = result * (seq_t)cur + (seq_t)(int)digits[i - 1];
        }
        val = result;
    }
    free(digits);
    return val;
}

seq_t a(idx_t n)
{
    if (n < 10u) return (seq_t)0;
    return A121265_a(n) - A121263_a(n);
}
