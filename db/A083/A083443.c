/*
 * A083443  Primes in A083441.
 * https://oeis.org/A083443
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, nonn, bref
 * Formula:   search: a(n) = n-th prime among A083441(k), k = 1, 2, ..., where
 *            A083441(k) = largest k-digit palindrome with digit sum k;
 *            primality checked by Miller-Rabin
 * Range:     u8 n <= 1, u16 n <= 1, u32 n <= 2, u64 n <= 2, u128 n <= 2,
 *            big any n
 * Validated: partial, pass, 3 terms through n = 3 (2026-11-21)
 * Helpers:   mulmod_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mulmod_seq.h"

static seq_t A083443_A083441_a(idx_t n)
{
    if (n == 0) return 0;
    idx_t half = n / 2;
    bool odd = (n & 1) != 0;
    unsigned char *dig = (unsigned char *)malloc((size_t)n);
    if (!dig) return 0;
    long rem = (long)n;
    for (idx_t pos = 0; pos < half; ++pos) {
        int min_d = (pos == 0) ? 1 : 0;
        for (int cand = 9; cand >= min_d; --cand) {
            long two_d = cand * 2;
            if (two_d > rem) continue;
            long new_rem = rem - two_d;
            long remaining_pairs = (long)(half - pos - 1);
            long max_rest = remaining_pairs * 18;
            if (odd) max_rest += 9;
            if (new_rem <= max_rest) {
                dig[pos] = (unsigned char)cand;
                dig[n - 1 - pos] = (unsigned char)cand;
                rem = new_rem;
                break;
            }
        }
    }
    if (odd) {
        int mid = (rem >= 0 && rem <= 9) ? (int)rem : 0;
        dig[half] = (unsigned char)mid;
    }
    seq_t result = 0;
    for (idx_t i = 0; i < n; ++i) {
        result = result * 10 + (int)dig[i];
    }
    free(dig);
    return result;
}

static seq_t A083443_powmod(seq_t b, seq_t e, seq_t m)
{
    seq_t r = 1;
    r = r % m;
    b = b % m;
    while (e > 0) {
        if (e % 2 == 1) r = mulmod_seq(r, b, m);
        e /= 2;
        if (e > 0) b = mulmod_seq(b, b, m);
    }
    return r;
}

static bool A083443_is_prime(seq_t n)
{
    static const int small[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    const int ns = (int)(sizeof small / sizeof small[0]);
    if (n < 2) return false;
    for (int i = 0; i < ns; ++i) {
        if (n % small[i] == 0) return n == (seq_t)small[i];
    }
    if (n / 41 < 41) return true;          /* n < 1681, no factor <= 37 */
    seq_t d = n - 1;
    int s = 0;
    while (d % 2 == 0) { d /= 2; ++s; }
    seq_t nm1 = n - 1;
    for (int i = 0; i < ns; ++i) {
        seq_t base = (seq_t)small[i];
        seq_t x = A083443_powmod(base, d, n);
        if (x == 1 || x == nm1) continue;
        bool comp = true;
        for (int r = 1; r < s; ++r) {
            x = mulmod_seq(x, x, n);
            if (x == nm1) { comp = false; break; }
        }
        if (comp) return false;
    }
    return true;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    idx_t found = 0;
    for (idx_t k = 1; k <= 4400; ++k) {
        /* even length > 2: divisible by 11; digit sum k divisible by 3: composite */
        if (k > 2 && ((k & 1) == 0 || k % 3 == 0)) continue;
        seq_t v = A083443_A083441_a(k);
        if (A083443_is_prime(v)) {
            ++found;
            if (found == n) return v;
        }
    }
    return 0;
}
