/*
 * A144813  Trajectory of 8 under iteration of the map k -> A087712(k).
 * https://oeis.org/A144813
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(0) = 8, a(n) = A087712(a(n-1)); A087712(k) concatenates the
 *            decimal prime-pi ranks of the prime factors of k (with
 *            multiplicity, in nondecreasing order)
 * Range:     u8 n <= 2, u16 n <= 3, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: full, pass, 56 terms through n = 55 (2026-11-26)
 * Helpers:   factor_u64, num_digits_u64, prime_pi_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/factor_u64.h"
#include "../utils/prime_pi_u64.h"
#include "../utils/num_digits_u64.h"

static uint64_t A087712_step(uint64_t m) {
    if (m <= 1) return 1;
    uint64_t facs[32];
    uint64_t exps[32];
    size_t cnt = 0;
    factor_u64(m, facs, exps, &cnt);
    uint64_t result = 0;
    for (size_t i = 0; i < cnt; ++i) {
        uint64_t r = prime_pi_u64(facs[i]);
        int d = num_digits_u64(r);
        uint64_t pw = 1;
        for (int j = 0; j < d; ++j) pw *= 10;
        for (uint64_t e = 0; e < exps[i]; ++e) {
            result = result * pw + r;
        }
    }
    return result;
}

static uint64_t A144813_traj[128];
static size_t A144813_have = 0;

seq_t a(idx_t n) {
    if (A144813_have == 0) {
        A144813_traj[0] = 8;
        A144813_have = 1;
    }
    while (A144813_have <= (size_t)n && A144813_have < 128) {
        A144813_traj[A144813_have] = A087712_step(A144813_traj[A144813_have - 1]);
        A144813_have++;
    }
    return (seq_t)A144813_traj[(size_t)n];
}
