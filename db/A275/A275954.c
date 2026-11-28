/*
 * A275954  a(n) = A225901(A273670(A225901(n))).
 * https://oeis.org/A275954
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A225901(A273670(A225901(n))); A225901 maps factorial-base
 *            digit d (radix k+1) to k+1-d when nonzero; A273670(m) is found
 *            by a search for the m-th number (counting from a(0)=1) with a
 *            maximal factorial-base digit
 * Range:     u8 n <= 23, u16 n <= 5039, u32 n <= 5039, u64 n <= 5039,
 *            u128 n <= 5039, big any n
 * Validated: full, pass, 5040 terms through n = 5039 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>

static seq_t A225901_conj(seq_t n)
{
    seq_t result = 0;
    seq_t fac = 1;
    seq_t base = 2;
    while (n > 0) {
        seq_t d = n % base;
        n = n / base;
        if (d != 0) result += (base - d) * fac;
        if (n > 0) {
            fac = fac * base;
            base = base + 1;
        }
    }
    return result;
}

static bool A273670_has_max(seq_t x)
{
    seq_t k = 1;
    while (x > 0) {
        seq_t mod = k + 1;
        if (x % mod == k) return true;
        x = x / mod;
        k = k + 1;
    }
    return false;
}

static seq_t A273670_a(seq_t m)
{
    seq_t cand = 1;   /* a(0) = 1 */
    seq_t i = 0;
    while (i < m) {
        cand = cand + 1;
        while (!A273670_has_max(cand)) cand = cand + 1;
        i = i + 1;
    }
    return cand;
}

seq_t a(idx_t n)
{
    seq_t x = A225901_conj((seq_t)n);
    seq_t y = A273670_a(x);
    return A225901_conj(y);
}
