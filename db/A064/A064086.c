/*
 * A064086  Condensed version of A064085: all terms of A064085 with values
 *          greater than 1 (which coincides with all terms of A064085 with
 *          nonprime power index).
 * https://oeis.org/A064086
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = A064085(A024619(n)), where A024619 lists the
 *            non-prime-powers and A064085(m) = (2^m - 1) / Product_{p^e || m}
 *            (2^(p^e) - 1)
 * Range:     u8 n <= 6, u16 n <= 11, u32 n <= 27, u64 n <= 49, u128 n <= 103,
 *            big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t A064085_a(idx_t n)
{
    if (n == 0)
        return 0;

    uint64_t N = (uint64_t)n;
    long long *c = (long long *)malloc((size_t)(N + 1) * sizeof(long long));
    if (!c)
        return 0;
    uint64_t i;
    for (i = 0; i <= N; i++)
        c[i] = 0;
    c[N] = 1;
    c[0] = -1;
    uint64_t deg = N;

    for (i = deg; i >= 1; i--)
        c[i - 1] += c[i];
    for (i = 0; i < deg; i++)
        c[i] = c[i + 1];
    deg -= 1;

    uint64_t m = N;
    uint64_t d;
    for (d = 2; d <= m; d++) {
        if (d * d > m)
            d = m;
        if (m % d != 0)
            continue;
        uint64_t q = 1;
        while (m % d == 0) {
            m /= d;
            q *= d;
        }
        uint64_t s = q - 1;
        if (s > 0 && s <= deg) {
            uint64_t k;
            for (i = deg; i + 1 > s; i--) {
                long long t = c[i];
                if (t != 0) {
                    for (k = 1; k <= s; k++)
                        c[i - k] -= t;
                }
                if (i == s)
                    break;
            }
            for (i = 0; i + s <= deg; i++)
                c[i] = c[i + s];
            deg -= s;
        }
        if (m == 1)
            break;
    }

    seq_t P = 0, Ng = 0;
    i = deg + 1;
    while (i-- > 0) {
        long long v = c[i];
        P = P * 2;
        Ng = Ng * 2;
        if (v > 0)
            P += (idx_t)v;
        else if (v < 0)
            Ng += (idx_t)(-v);
    }
    free(c);
    return P - Ng;
}

static bool A024619_is_prime_power(uint64_t x)
{
    if (x < 2)
        return true;

    uint64_t remaining = x;
    int distinct = 0;

    for (uint64_t p = 2; p * p <= remaining; ++p) {
        if (remaining % p == 0) {
            ++distinct;
            if (distinct > 1)
                return false;
            while (remaining % p == 0)
                remaining /= p;
        }
    }

    if (remaining > 1)
        ++distinct;

    return distinct == 1;
}

static uint64_t A024619_a(idx_t n)
{
    static uint64_t *seq = NULL;
    static size_t seq_len = 0;
    static size_t seq_cap = 0;
    static uint64_t next_num = 2;

    if (n == 0)
        return 0;

    size_t target = (size_t)(n - 1);

    if (target >= seq_len) {
        if (target >= seq_cap) {
            size_t new_cap = seq_cap ? seq_cap : 32;
            while (new_cap <= target)
                new_cap *= 2;
            uint64_t *tmp = (uint64_t *)realloc(seq, new_cap * sizeof(uint64_t));
            if (!tmp)
                return 0;
            seq = tmp;
            seq_cap = new_cap;
        }
        for (; seq_len <= target; ++seq_len) {
            while (A024619_is_prime_power(next_num))
                ++next_num;
            seq[seq_len] = next_num;
            ++next_num;
        }
    }

    return seq[target];
}

seq_t a(idx_t n)
{
    if (n == 0)
        return 0;
    uint64_t m = A024619_a(n);
    return A064085_a((idx_t)m);
}
