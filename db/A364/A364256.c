/*
 * A364256  a(n) = gcd(n, A243071(n)).
 * https://oeis.org/A364256
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = gcd(n, A243071(n)), with A243071(1) = 0, A243071(2) = 1,
 *            A243071(2n) = 2*A243071(n), A243071(2n+1) = 1 +
 *            2*A243071(A064989(2n+1)); A243071(n) is computed modulo n, since
 *            gcd(n, x) = gcd(n, x mod n)
 * Range:     u8 n <= 343, u16 n <= 16384, u32 n <= 16384, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   addmod_u64, factor_u64, gcd_u64, is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include "../utils/factor_u64.h"
#include "../utils/is_prime.h"
#include "../utils/addmod_u64.h"
#include "../utils/gcd_u64.h"

static uint64_t A243071_prev_prime(uint64_t n)
{
    uint64_t p = n - 1;
    for (;; --p) {
        if (is_prime((idx_t)p)) return p;
    }
}

/* A064989 for odd m > 1 */
static uint64_t A243071_f(uint64_t m)
{
    uint64_t pr[64];
    uint64_t ex[64];
    size_t cnt = 0;
    size_t i;
    uint64_t res = 1;
    factor_u64(m, pr, ex, &cnt);
    for (i = 0; i < cnt; ++i) {
        uint64_t b, e;
        if (pr[i] == 2) continue;
        b = A243071_prev_prime(pr[i]);
        for (e = 0; e < ex[i]; ++e) res *= b;
    }
    return res;
}

/* A243071(n) mod m, for m >= 2 */
static uint64_t A364256_go_mod(uint64_t n, uint64_t m)
{
    if (n == 1) return 0;
    if (n == 2) return 1 % m;
    if ((n & 1ULL) == 0) {
        unsigned k = 0;
        unsigned j;
        uint64_t v;
        while ((n & 1ULL) == 0) { n >>= 1; ++k; }
        if (n == 1) { v = 1 % m; k -= 1; }
        else v = A364256_go_mod(n, m);
        for (j = 0; j < k; ++j) v = addmod_u64(v, v, m);
        return v;
    }
    {
        uint64_t v = A364256_go_mod(A243071_f(n), m);
        v = addmod_u64(v, v, m);
        return addmod_u64(v, 1 % m, m);
    }
}

seq_t a(idx_t n)
{
    uint64_t r;
    if (n < 1) return (seq_t)0;
    if (n == 1) return (seq_t)1;
    r = A364256_go_mod((uint64_t)n, (uint64_t)n);
    return (seq_t)gcd_u64((uint64_t)n, r);
}
