/*
 * A270834  Numbers n such that A256832(n)/A000129(n-1) is not divisible by n.
 * https://oeis.org/A270834
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m with Product_{k=1..m, k != m-1} Pell(k) not
 *            divisible by m; computed by search: for odd prime p this holds
 *            iff the rank of apparition of p in Pell numbers equals p-1 (p =
 *            +-1 mod 8) or p+1 (otherwise); 9 is the only known composite
 *            term
 * Range:     u8 n <= 21, u16 n <= 2462, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   is_prime, mem, mulmod
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/is_prime.h"
#include "../utils/mulmod.h"
#include "../utils/mem.h"

/* Pell(k) mod m via matrix power of [[2,1],[1,0]] */
static uint64_t A270834_pell_mod(uint64_t k, uint64_t m)
{
    uint64_t b00 = 2 % m, b01 = 1 % m, b10 = 1 % m, b11 = 0;
    uint64_t r00 = 1 % m, r01 = 0, r10 = 0, r11 = 1 % m;
    while (k > 0) {
        if (k & 1ULL) {
            uint64_t t00 = (mulmod(b00, r00, m) + mulmod(b01, r10, m)) % m;
            uint64_t t01 = (mulmod(b00, r01, m) + mulmod(b01, r11, m)) % m;
            uint64_t t10 = (mulmod(b10, r00, m) + mulmod(b11, r10, m)) % m;
            uint64_t t11 = (mulmod(b10, r01, m) + mulmod(b11, r11, m)) % m;
            r00 = t00; r01 = t01; r10 = t10; r11 = t11;
        }
        uint64_t s00 = (mulmod(b00, b00, m) + mulmod(b01, b10, m)) % m;
        uint64_t s01 = (mulmod(b00, b01, m) + mulmod(b01, b11, m)) % m;
        uint64_t s10 = (mulmod(b10, b00, m) + mulmod(b11, b10, m)) % m;
        uint64_t s11 = (mulmod(b10, b01, m) + mulmod(b11, b11, m)) % m;
        b00 = s00; b01 = s01; b10 = s10; b11 = s11;
        k >>= 1;
    }
    return r01;
}

static bool A270834_is_term(uint64_t p)
{
    if (p == 9) return true;
    if (p < 3) return false;
    if (!is_prime((idx_t)p)) return false;
    uint64_t r = p % 8;
    uint64_t N = (r == 1 || r == 7) ? p - 1 : p + 1;
    if (A270834_pell_mod(N, p) != 0) return false;
    uint64_t t = N;
    for (uint64_t q = 2; q * q <= t; q += (q == 2 ? 1 : 2)) {
        if (t % q == 0) {
            if (A270834_pell_mod(N / q, p) == 0) return false;
            while (t % q == 0) t /= q;
        }
    }
    if (t > 1) {
        if (A270834_pell_mod(N / t, p) == 0) return false;
    }
    return true;
}

static seq_t *A270834_terms = NULL;
static size_t A270834_len = 0, A270834_cap = 0;
static uint64_t A270834_next = 3;

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    while (A270834_len < (size_t)n) {
        uint64_t c = A270834_next++;
        if (!A270834_is_term(c)) continue;
        if (A270834_len == A270834_cap) {
            size_t nc = A270834_cap ? A270834_cap * 2 : 1024;
            seq_t *p = mem_resize(seq_t, A270834_terms, nc);
            if (!p) return 0;
            A270834_terms = p;
            A270834_cap = nc;
        }
        A270834_terms[A270834_len++] = (seq_t)c;
    }
    return A270834_terms[n - 1];
}
