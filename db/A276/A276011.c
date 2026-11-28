/*
 * A276011  Permutation of nonnegative integers: a(n) =
 *          A273662(A225901(A273670(n))).
 * https://oeis.org/A276011
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A273662(A225901(A273670(n))); computed by search/scan:
 *            A273670 = numbers with a maximal factorial-base digit, A225901 =
 *            nonzero digit d of radix k -> k-d, A273662(m) = count of k in
 *            2..m whose factorial-base representation has a digit 1
 * Range:     u8 n <= 95, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>

static bool A276011_has_max(idx_t x)
{
    idx_t k = 1;
    while (x > 0) {
        idx_t mod = k + 1;
        if (x % mod == k) return true;
        x /= mod;
        k++;
    }
    return false;
}

static bool A276011_has_one(idx_t x)
{
    idx_t base = 2;
    while (x > 0) {
        if (x % base == 1) return true;
        x /= base;
        base++;
    }
    return false;
}

static idx_t A276011_A225901(idx_t x)
{
    idx_t res = 0, w = 1, k = 2;
    while (x > 0) {
        idx_t d = x % k;
        x /= k;
        if (d != 0) res += (k - d) * w;
        w *= k;
        k++;
    }
    return res;
}

seq_t a(idx_t n)
{
    idx_t cnt = 0, x = 0;
    while (cnt <= n) {
        x++;
        if (A276011_has_max(x)) cnt++;
    }
    idx_t m = A276011_A225901(x);
    idx_t s = 0;
    for (idx_t k = 2; k <= m; ++k)
        if (A276011_has_one(k)) s++;
    return (seq_t)s;
}
