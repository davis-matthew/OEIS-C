/*
 * A160963  Row sums of triangle defined in A120852.
 * https://oeis.org/A160963
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = sum of row n of A120852, where row r is t(r,m) = 1 +
 *            (m-1)*L_{r-1}, m = 1..r, L_0 = 1, and L_r = largest prime (or 1)
 *            in row r. a(n) = n + L_{n-1}*n*(n-1)/2
 * Range:     u8 n <= 5, u16 n <= 13, u32 n <= 30, u64 n <= 35, u128 n <= 35,
 *            big any n
 * Validated: partial, pass, 35 terms through n = 35 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "../utils/is_prime_u64.h"

static bool A160963_fits_u64(seq_t v)
{
    if (sizeof(seq_t) <= 8) return true;
    return !((seq_t)UINT64_MAX < v);
}

static bool A160963_is_prime(seq_t n) {
    if (n < 2) return false;
    if (A160963_fits_u64(n)) return is_prime_u64((uint64_t)n);
    if (n == 2 || n == 3) return true;
    if ((n & 1) == 0) return false;

    seq_t d = n - 1;
    unsigned s = 0;
    while ((d & 1) == 0) {
        d >>= 1;
        s++;
    }

    static const int base_list[] = {2,3,5,7,11,13,17,19,23,29,31,37};
    const int num_bases = sizeof(base_list)/sizeof(base_list[0]);

    for (int i = 0; i < num_bases; i++) {
        seq_t b = (seq_t)base_list[i];
        if (b >= n) continue;

        seq_t x = 1;
        seq_t pw = b % n;
        seq_t e = d;
        while (e > 0) {
            if (e & 1) x = (x * pw) % n;
            pw = (pw * pw) % n;
            e >>= 1;
        }

        if (x == 1 || x == n - 1) continue;

        bool cont = false;
        for (unsigned r = 1; r < s; r++) {
            x = (x * x) % n;
            if (x == n - 1) { cont = true; break; }
        }
        if (!cont) return false;
    }
    return true;
}

seq_t a(idx_t n) {
    seq_t diff = 1;
    for (idx_t r = 1; r < n; ++r) {
        seq_t val = 1;
        seq_t lp = 1;
        for (idx_t m = 1; m <= r; ++m) {
            if (A160963_is_prime(val)) lp = val;
            val += diff;
        }
        diff = lp;
    }
    seq_t nn = (seq_t)n;
    seq_t tri;
    if (n % 2 == 0) tri = (nn / 2) * (nn - 1);
    else tri = nn * ((nn - 1) / 2);
    return nn + diff * tri;
}
