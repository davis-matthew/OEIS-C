/*
 * A253883  Permutation of natural numbers: a(n) = A243505(A122111(n)).
 * https://oeis.org/A253883
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A243505(A122111(n)); A122111 = conjugate-partition map on
 *            prime indices, A243505(k) = A122111(A064216(k)), A064216(k)
 *            replaces each prime p of 2k-1 by prevprime(p)
 * Range:     u8 n <= 6, u16 n <= 12, u32 n <= 25, u64 n <= 33, u128 n <= 36,
 *            big any n
 * Validated: partial, pass, 36 terms through n = 36 (2026-11-21)
 * Helpers:   bit_length, factor_u64, ipow_idx, is_prime_seq, nth_prime,
 *            prime_pi
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/factor_u64.h"
#include "../utils/ipow_idx.h"
#include "../utils/prime_pi.h"
#include "../utils/nth_prime.h"
#include "../utils/is_prime_seq.h"
#include "../utils/bit_length.h"

/* Conjugate-partition map: groups (index, freq) sorted ascending by index */
static seq_t A253883_conj(const idx_t *ix, const idx_t *fr, size_t k)
{
    idx_t remaining = 0;
    for (size_t i = 0; i < k; ++i) remaining += fr[i];
    seq_t result = (seq_t)1;
    idx_t last_part = 1;
    for (size_t i = 0; i < k; ++i) {
        idx_t length = ix[i] - last_part + 1;
        seq_t pv = (seq_t)nth_prime(remaining);
        result = result * ipow_idx(pv, length);
        remaining -= fr[i];
        last_part = ix[i] + 1;
    }
    return result;
}

static seq_t A253883_A122111(idx_t n)
{
    if (n <= 1) return (seq_t)1;
    uint64_t pr[64], ex[64];
    size_t cnt = 0;
    factor_u64((uint64_t)n, pr, ex, &cnt);
    idx_t ix[64], fr[64];
    for (size_t i = 0; i < cnt; ++i) {
        ix[i] = (idx_t)prime_pi((idx_t)pr[i]);
        fr[i] = (idx_t)ex[i];
    }
    return A253883_conj(ix, fr, cnt);
}

static idx_t A253883_prevprime_index(seq_t p)
{
    seq_t q = p - 1;
    while (q >= 2 && !is_prime_seq(q)) --q;
    return (idx_t)prime_pi((idx_t)q);
}

seq_t a(idx_t n)
{
    seq_t m = A253883_A122111(n);
    seq_t t = (m * 2) - 1;
    if (t <= 1) return (seq_t)1;

    idx_t ix[600], fr[600];
    size_t k = 0;

    if (bit_length(t) <= 64) {
        uint64_t pr[64], ex[64];
        size_t cnt = 0;
        factor_u64((uint64_t)t, pr, ex, &cnt);
        for (size_t i = 0; i < cnt; ++i) {
            ix[k] = A253883_prevprime_index((seq_t)pr[i]);
            fr[k] = (idx_t)ex[i];
            ++k;
        }
    } else {
        seq_t rem = t;
        for (idx_t d = 2; d <= 100000 && rem > 1; ++d) {
            idx_t e = 0;
            while (rem % d == 0) { rem = rem / d; ++e; }
            if (e && k < 599) {
                ix[k] = A253883_prevprime_index((seq_t)d);
                fr[k] = e;
                ++k;
            }
        }
        if (rem > 1) {
            ix[k] = A253883_prevprime_index(rem);
            fr[k] = 1;
            ++k;
        }
    }
    /* insertion sort by index (order is normally already ascending) */
    for (size_t i = 1; i < k; ++i) {
        idx_t vi = ix[i], vf = fr[i];
        size_t j = i;
        while (j > 0 && ix[j - 1] > vi) { ix[j] = ix[j - 1]; fr[j] = fr[j - 1]; --j; }
        ix[j] = vi; fr[j] = vf;
    }
    return A253883_conj(ix, fr, k);
}
