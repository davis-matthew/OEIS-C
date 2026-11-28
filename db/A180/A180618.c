/*
 * A180618  The next smallest pandigital multiple of the pandigital number
 *          A050278(n).
 * https://oeis.org/A180618
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = k*A050278(n) for the smallest k>=2 such that k*A050278(n)
 *            contains every digit 0-9 (search over k)
 * Range:     u8 none, u16 none, u32 n <= 1, u64 n <= 18, u128 n <= 18,
 *            big any n
 * Validated: partial, pass, 18 terms through n = 18 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>

static const idx_t A180618_fact[10] = {
    1ULL, 1ULL, 2ULL, 6ULL, 24ULL,
    120ULL, 720ULL, 5040ULL, 40320ULL, 362880ULL
};

static seq_t A180618_pandigital(idx_t n)
{
    idx_t rank = n - 1;
    idx_t first_idx = rank / A180618_fact[9];
    unsigned first_digit = 1 + (unsigned)first_idx;
    idx_t rem = rank % A180618_fact[9];
    bool used[10] = {false, false, false, false, false, false, false, false, false, false};
    used[first_digit] = true;
    seq_t value = (seq_t)first_digit;
    for (int pos = 1; pos < 10; ++pos) {
        idx_t perms_left = A180618_fact[9 - pos];
        for (int d = 0; d <= 9; ++d) {
            if (used[d]) continue;
            if (rem < perms_left) {
                value = value * 10 + (seq_t)d;
                used[d] = true;
                break;
            } else {
                rem -= perms_left;
            }
        }
    }
    return value;
}

static bool A180618_has_all(seq_t x)
{
    unsigned mask = 0;
    while (x != 0) {
        int d = (int)(x % 10);
        mask |= 1u << d;
        if (mask == 1023u) return true;
        x /= 10;
    }
    return mask == 1023u;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    seq_t m = A180618_pandigital(n);
    seq_t v = m;
    for (;;) {
        v += m;
        if (A180618_has_all(v)) return v;
    }
}
