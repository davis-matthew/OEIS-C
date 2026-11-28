/*
 * A100762  Let n = 2^e_2 * 3^e_3 * 5^e_5 * ... be the prime factorization of
 *          n and let P(n) = A100549(n); then a(n) = Product_{ q <= P(n) }
 *          q^e_q; a(1) = 1 by convention.
 * https://oeis.org/A100762
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Product_{ q <= P(n) } q^e_q, P(n) = A100549(n) = largest
 *            prime <= 1 + max exponent in n; a(1)=1
 * Range:     u8 n <= 255, u16 n <= 16384, u32 n <= 16384, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

static bool A100762_small_prime(uint64_t x)
{
    if (x < 2) return false;
    for (uint64_t d = 2; d * d <= x; ++d)
        if (x % d == 0) return false;
    return true;
}

seq_t a(idx_t n)
{
    if (n <= 1) return 1;
    uint64_t pr[32], ex[32];
    int cnt = 0;
    uint64_t tmp = (uint64_t)n;
    uint64_t max_exp = 0;
    for (uint64_t p = 2; p * p <= tmp; ++p) {
        if (tmp % p == 0) {
            uint64_t e = 0;
            while (tmp % p == 0) { tmp /= p; ++e; }
            pr[cnt] = p; ex[cnt] = e; ++cnt;
            if (e > max_exp) max_exp = e;
        }
    }
    if (tmp > 1) {
        pr[cnt] = tmp; ex[cnt] = 1; ++cnt;
        if (max_exp < 1) max_exp = 1;
    }
    uint64_t P = 1;
    for (uint64_t x = max_exp + 1; x >= 2; --x) {
        if (A100762_small_prime(x)) { P = x; break; }
    }
    seq_t res = 1;
    for (int i = 0; i < cnt; ++i) {
        if (pr[i] <= P) {
            for (uint64_t k = 0; k < ex[i]; ++k) res *= (seq_t)pr[i];
        }
    }
    return res;
}
