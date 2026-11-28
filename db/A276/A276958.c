/*
 * A276958  Permutation of natural numbers: a(A255411(n)) = A153880(n),
 *          a(A256450(n)) = A273670(n).
 * https://oeis.org/A276958
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A153880(r) if n has no digit 1 in factorial base (r =
 *            index of n in A255411, i.e. n = A255411(r)); otherwise a(n) =
 *            A273670(r) with n = A256450(r). Computed by direct digit
 *            analysis and search
 * Range:     u8 n <= 225, u16 n <= 10080, u32 n <= 10080, u64 n <= 10080,
 *            u128 n <= 10080, big any n
 * Validated: full, pass, 10080 terms through n = 10080 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A256450_has1(idx_t x)
{
    idx_t b = 2;
    while (x > 0) {
        if (x % b == 1) return true;
        x /= b;
        ++b;
    }
    return false;
}

static bool A273670_maxdig(idx_t x)
{
    idx_t k = 1;
    while (x > 0) {
        if (x % (k + 1) == k) return true;
        x /= (k + 1);
        ++k;
    }
    return false;
}

static seq_t A153880_val(idx_t m)
{
    seq_t result = 0;
    seq_t fac = 2;
    idx_t i = 1;
    while (m > 0) {
        idx_t d = m % (i + 1);
        result += (seq_t)d * fac;
        m = (m - d) / (i + 1);
        fac *= (seq_t)(i + 2);
        ++i;
    }
    return result;
}

seq_t a(idx_t n)
{
    if (!A256450_has1(n)) {
        /* n = A255411(m): shift right, decrement nonzero digits */
        idx_t x = n / 2;          /* drop place-1 digit (0) */
        idx_t b = 3;
        idx_t w = 1;
        idx_t m = 0;
        while (x > 0) {
            idx_t d = x % b;
            idx_t e = d ? d - 1 : 0;
            m += e * w;
            x /= b;
            w *= (b - 1);
            ++b;
        }
        return A153880_val(m);
    } else {
        idx_t cnt = 0;
        for (idx_t j = 1; j < n; ++j)
            if (A256450_has1(j)) ++cnt;
        /* A273670(cnt): a(0)=1, then increasing numbers with a maximal digit */
        idx_t cand = 1;
        for (idx_t k = 0; k < cnt; ++k) {
            ++cand;
            while (!A273670_maxdig(cand)) ++cand;
        }
        return (seq_t)cand;
    }
}
