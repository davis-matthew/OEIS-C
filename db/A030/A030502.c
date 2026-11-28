/*
 * A030502  n-th partial sum of A030496.
 * https://oeis.org/A030502
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} A030496(k), where A030496 lists permutations
 *            of 1..m (m=1,2,...) in antilexicographic order, concatenated
 * Range:     u8 n <= 58, u16 n <= 58, u32 n <= 58, u64 n <= 58, u128 n <= 58,
 *            big any n
 * Validated: partial, pass, 58 terms through n = 58 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A030496_a(idx_t n)
{
    idx_t m     = 0;
    idx_t sum   = 0;
    idx_t fact  = 1;

    for (m = 1; ; ++m) {
        fact *= m;
        if (fact > (UINT64_MAX - sum) / m) {
            break;
        }
        idx_t block = fact * m;
        if (sum + block >= n) {
            break;
        }
        sum += block;
    }

    idx_t offset0  = n - sum - 1;
    idx_t perm_id  = offset0 / m;
    idx_t pos_in_p = offset0 % m;

    idx_t rank_std = fact - 1 - perm_id;

    idx_t fact_arr[64];
    fact_arr[0] = 1;
    for (idx_t i = 1; i <= m; ++i) fact_arr[i] = fact_arr[i - 1] * i;

    idx_t digits[64];
    for (idx_t i = 0; i < m; ++i) digits[i] = i + 1;

    idx_t r = rank_std;
    for (idx_t i = 0; i < m; ++i) {
        idx_t blocksize = fact_arr[m - 1 - i];
        idx_t index = r / blocksize;
        r %= blocksize;

        idx_t val = digits[index];
        if (i == pos_in_p) {
            return (seq_t)val;
        }

        for (idx_t j = index; j + 1 < m - i; ++j) {
            digits[j] = digits[j + 1];
        }
    }
    return (seq_t)0;
}

seq_t a(idx_t n)
{
    seq_t s = 0;
    for (idx_t i = 1; i <= n; ++i) {
        s += A030496_a(i);
    }
    return s;
}
