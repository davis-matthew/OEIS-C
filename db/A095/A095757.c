/*
 * A095757  Number of A095747-primes in range ]2^n,2^(n+1)].
 * https://oeis.org/A095757
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of primes p in ]2^n, 2^(n+1)] whose binary form
 *            has 1 at both ends and differing bits in every other mirrored
 *            pair (A095747 primes); computed by enumerating the candidates,
 *            2^ceil((n-1)/2) of them
 * Range:     u8 n <= 7, u16 n <= 15, u32 n <= 31, u64 n <= 33, u128 n <= 33,
 *            big any n
 * Validated: partial, pass, 33 terms through n = 33 (2026-11-21)
 * Helpers:   is_prime_u64, mulmod_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include "../utils/is_prime_u64.h"
#include "../utils/mulmod_seq.h"

static bool A095757_is_prime_big(seq_t n)
{
    static const int bases[] = {2,3,5,7,11,13,17,19,23,29,31,37};
    seq_t d = n - 1;
    unsigned s = 0;
    while ((d & 1) == 0) { d >>= 1; s++; }
    for (int i = 0; i < 12; i++) {
        seq_t b = (seq_t)bases[i];
        seq_t x = 1, p = b % n, e = d;
        while (e > 0) {
            if ((e & 1) != 0) x = mulmod_seq(x, p, n);
            p = mulmod_seq(p, p, n);
            e >>= 1;
        }
        if (x == 1 || x == n - 1) continue;
        bool ok = false;
        for (unsigned r = 1; r < s; r++) {
            x = mulmod_seq(x, x, n);
            if (x == n - 1) { ok = true; break; }
        }
        if (!ok) return false;
    }
    return true;
}

seq_t a(idx_t n)
{
    unsigned L = (unsigned)n + 1;           /* bit length of candidates */
    if (L > 8 * sizeof(seq_t)) return 0;
    unsigned pairs = 0;
    while (1 + pairs < L - 1 - (1 + pairs)) pairs++;
    unsigned f = pairs + ((L & 1) && L >= 3 ? 1 : 0);
    uint64_t total = (uint64_t)1 << f;
    seq_t one = 1;
    seq_t base = (one << (L - 1)) | 1;
    seq_t count = 0;
    for (uint64_t m = 0; m < total; m++) {
        seq_t v = base;
        for (unsigned j = 0; j < pairs; j++) {
            unsigned i = 1 + j;
            if ((m >> j) & 1) v = v | (one << i);
            else v = v | (one << (L - 1 - i));
        }
        if (f > pairs && ((m >> pairs) & 1)) v = v | (one << ((L - 1) / 2));
        bool pr;
        if (L <= 64) pr = is_prime_u64((uint64_t)v);
        else pr = A095757_is_prime_big(v);
        if (pr) count++;
    }
    return count;
}
