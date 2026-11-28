/*
 * A218860  Unique integers appearing in A066135, in order of appearance.
 * https://oeis.org/A218860
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   search: run through n = 1, 2, 3, ... computing A066135(n) =
 *            least m > 1 with m | sigma_n(m), and keep each value the first
 *            time it appears
 * Range:     u8 n <= 6, u16 n <= 10, u32 n <= 29, u64 n <= 29, u128 n <= 29,
 *            big any n
 * Validated: partial, pass, 29 terms through n = 29 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#define A218860_MAX 4096

static uint64_t A218860_list[A218860_MAX];
static size_t A218860_cnt = 0;
static uint64_t A218860_next_n = 1;

static uint64_t A218860_powmod(uint64_t base, uint64_t exp, uint64_t mod) {
    uint64_t res = 1 % mod;
    base %= mod;
    while (exp > 0) {
        if (exp & 1) res = (uint64_t)((unsigned __int128)res * base % mod);
        base = (uint64_t)((unsigned __int128)base * base % mod);
        exp >>= 1;
    }
    return res;
}

/* sigma_n(m) mod m, factoring m by trial division */
static uint64_t A218860_sigma_mod(uint64_t m, uint64_t n) {
    uint64_t tmp = m;
    uint64_t sigma = 1 % m;
    uint64_t p = 2;
    while (p * p <= tmp) {
        if (tmp % p == 0) {
            uint32_t e = 0;
            while (tmp % p == 0) { tmp /= p; ++e; }
            uint64_t pn = A218860_powmod(p, n, m);
            uint64_t term = 1 % m, sum = 1 % m;
            for (uint32_t j = 0; j < e; ++j) {
                term = (uint64_t)((unsigned __int128)term * pn % m);
                sum = (sum + term) % m;
            }
            sigma = (uint64_t)((unsigned __int128)sigma * sum % m);
            if (sigma == 0) return 0;
        }
        p += (p == 2) ? 1 : 2;
    }
    if (tmp > 1) {
        uint64_t pn = A218860_powmod(tmp, n, m);
        uint64_t sum = (1 + pn) % m;
        sigma = (uint64_t)((unsigned __int128)sigma * sum % m);
    }
    return sigma;
}

static uint64_t A218860_A066135(uint64_t n) {
    uint64_t m = 2;
    while (A218860_sigma_mod(m, n) != 0) ++m;
    return m;
}

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)0;
    while ((uint64_t)A218860_cnt < (uint64_t)n && A218860_cnt < A218860_MAX) {
        uint64_t v = A218860_A066135(A218860_next_n++);
        bool seen = false;
        size_t i;
        for (i = 0; i < A218860_cnt; ++i) {
            if (A218860_list[i] == v) { seen = true; break; }
        }
        if (!seen) A218860_list[A218860_cnt++] = v;
    }
    if ((uint64_t)n > (uint64_t)A218860_cnt) return (seq_t)0;
    return (seq_t)A218860_list[n - 1];
}
