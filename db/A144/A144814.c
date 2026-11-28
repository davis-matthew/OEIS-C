/*
 * A144814  Trajectory of 10 under iteration of the map k -> A087712(k).
 * https://oeis.org/A144814
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 10, a(n) = A087712(a(n-1)); A087712(1)=1, A087712(p_k)=k,
 *            otherwise concatenate the decimal prime-index ranks of the prime
 *            factors in nondecreasing order
 * Range:     u8 n <= 4, u16 n <= 9, u32 n <= 33, u64 n <= 33, u128 n <= 33,
 *            big any n
 * Validated: partial, pass, 34 terms through n = 33 (2026-11-21)
 * Helpers:   factor_u64, mem, prime_pi_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/mem.h"
#include "../utils/factor_u64.h"
#include "../utils/prime_pi_u64.h"

static seq_t A087712_step(seq_t k) {
    if (k == 1) return (seq_t)1;
    uint64_t v = (uint64_t)k;
    uint64_t facs[32];
    uint64_t exps[32];
    size_t cnt = 0;
    factor_u64(v, facs, exps, &cnt);
    if (cnt == 1 && exps[0] == 1) {
        return (seq_t)prime_pi_u64(v);
    }
    seq_t result = 0;
    for (size_t i = 0; i < cnt; ++i) {
        uint64_t r = prime_pi_u64(facs[i]);
        seq_t pw = 1;
        uint64_t t = r;
        while (t) { pw *= 10; t /= 10; }
        for (uint64_t e = 0; e < exps[i]; ++e) {
            result = result * pw + (seq_t)r;
        }
    }
    return result;
}

static seq_t *traj_cache = NULL;
static size_t traj_len = 0;
static size_t traj_cap = 0;

seq_t a(idx_t n) {
    if (traj_cache == NULL) {
        traj_cap = 64;
        traj_cache = mem_new(seq_t, traj_cap);
        traj_cache[0] = (seq_t)10;
        traj_len = 1;
    }
    while (traj_len <= (size_t)n) {
        if (traj_len >= traj_cap) {
            traj_cap *= 2;
            traj_cache = mem_resize(seq_t, traj_cache, traj_cap);
        }
        traj_cache[traj_len] = A087712_step(traj_cache[traj_len - 1]);
        traj_len++;
    }
    return traj_cache[n];
}
