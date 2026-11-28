/*
 * A028325  Odd elements to the right of the central elements of the 5-Pascal
 *          triangle A028313.
 * https://oeis.org/A028325
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th odd element T(r,k), k > r/2, in row order of
 *            A028313, where T(r,k) = C(r,k) + 3*C(r-2,k-1) (T(r,k) = 1 for r
 *            <= 1); parity is tested via Lucas' theorem so overflow never
 *            affects counting
 * Range:     u8 n <= 21, u16 n <= 67, u32 n <= 205, u64 n <= 613,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   gcd
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/gcd.h"

static seq_t A028313_binom_idx(idx_t n, idx_t k)
{
    if (k > n) return 0;
    if (k == 0 || k == n) return 1;
    if (k > n - k) k = n - k;
    seq_t res = 1;
    for (idx_t i = 1; i <= k; ++i) {
        seq_t num = (seq_t)(n - k + i);
        seq_t den = (seq_t)i;
        seq_t g = gcd(num, den);
        num /= g;
        den /= g;
        g = gcd(res, den);
        res /= g;
        den /= g;
        res *= num;
        res /= den;
    }
    return res;
}

static seq_t A028313_elem(idx_t r, idx_t k)
{
    if (r <= 1) return 1;
    seq_t val = A028313_binom_idx(r, k);
    if (k > 0) {
        seq_t add = A028313_binom_idx(r - 2, k - 1);
        val += 3 * add;
    }
    return val;
}

/* parity of C(n,k) by Lucas' theorem */
static int A028325_binom_odd(idx_t n, idx_t k)
{
    if (k > n) return 0;
    return (k & ~n) == 0 ? 1 : 0;
}

static bool A028325_elem_odd(idx_t r, idx_t k)
{
    if (r <= 1) return true;
    int p = A028325_binom_odd(r, k);
    if (k > 0) p ^= A028325_binom_odd(r - 2, k - 1); /* 3*x has parity of x */
    return p != 0;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    for (idx_t r = 1;; ++r) {
        for (idx_t k = (r + 2) / 2; k <= r; ++k) {
            if (A028325_elem_odd(r, k)) {
                if (count == n) return A028313_elem(r, k);
                ++count;
            }
        }
    }
}
