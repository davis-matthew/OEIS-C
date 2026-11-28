/*
 * A145787  Number of times you have to move n cards from one pile to another
 *          doing one up, one down, until you obtain the initial sequence.
 * https://oeis.org/A145787
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A019567(floor(n/2)), where A019567(m) = least k >= 1 with
 *            2^k == +-1 (mod 4m+1)
 * Range:     u8 n <= 127, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   powmod
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "../utils/powmod.h"

static void A019567_factor_distinct(uint64_t n, uint64_t *pfs, uint64_t *cnt)
{
    uint64_t c = 0;
    if (n % 2 == 0) {
        pfs[c++] = 2;
        while (n % 2 == 0) n /= 2;
    }
    for (uint64_t i = 3; i * i <= n; i += 2) {
        if (n % i == 0) {
            pfs[c++] = i;
            while (n % i == 0) n /= i;
        }
    }
    if (n > 1) pfs[c++] = n;
    *cnt = c;
}

static uint64_t A019567_phi_uint64(uint64_t m)
{
    uint64_t res = m;
    if (m % 2 == 0) {
        res -= res / 2;
        while (m % 2 == 0) m /= 2;
    }
    for (uint64_t i = 3; i * i <= m; i += 2) {
        if (m % i == 0) {
            res -= res / i;
            while (m % i == 0) m /= i;
        }
    }
    if (m > 1) res -= res / m;
    return res;
}

static seq_t A019567_a(uint64_t n)
{
    if (n == 0) return (seq_t)1;
    uint64_t mod64 = 4 * n + 1;
    uint64_t phi = A019567_phi_uint64(mod64);
    uint64_t ord = phi;
    uint64_t pf[64], pc, i;
    A019567_factor_distinct(phi, pf, &pc);
    for (i = 0; i < pc; ++i) {
        uint64_t p = pf[i];
        while (ord % p == 0) {
            uint64_t cand = ord / p;
            if (powmod((seq_t)2, cand, (seq_t)mod64) == (seq_t)1) {
                ord = cand;
            } else break;
        }
    }
    uint64_t ans = ord;
    if (ord % 2 == 0) {
        uint64_t half = ord / 2;
        if (powmod((seq_t)2, half, (seq_t)mod64) == (seq_t)(mod64 - 1)
            && half < ans) {
            ans = half;
        }
    }
    return (seq_t)ans;
}

seq_t a(idx_t n)
{
    return A019567_a((uint64_t)(n / 2));
}
