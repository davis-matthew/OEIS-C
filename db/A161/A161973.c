/*
 * A161973  Primes in A136251 in order of appearance.
 * https://oeis.org/A161973
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th prime value among b(k) = prime(k) mod
 *            digitsum(prime(k)) (A136251), in order of k; found by
 *            incremental search
 * Range:     u8 n <= 93, u16 n <= 93, u32 n <= 93, u64 n <= 93, u128 n <= 93,
 *            big any n
 * Validated: partial, pass, 93 terms through n = 93 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>

static bool A161973_small_prime(uint64_t x)
{
    if (x < 2) return false;
    for (uint64_t d = 2; d * d <= x; ++d)
        if (x % d == 0) return false;
    return true;
}

seq_t a(idx_t n)
{
    static uint32_t *pr = NULL;
    static size_t psz = 0, pcap = 0;
    static uint32_t *res = NULL;
    static size_t rsz = 0, rcap = 0;
    static uint32_t cand = 2;

    if (n == 0) return (seq_t)0;

    while (rsz < (size_t)n) {
        /* find next prime */
        uint32_t p = cand;
        for (;;) {
            bool ok = true;
            for (size_t i = 0; i < psz; ++i) {
                uint64_t q = pr[i];
                if (q * q > p) break;
                if (p % q == 0) { ok = false; break; }
            }
            if (ok) break;
            p += (p == 2) ? 1 : 2;
        }
        cand = p + ((p == 2) ? 1 : 2);
        if (psz == pcap) {
            pcap = pcap ? pcap * 2 : 1024;
            pr = (uint32_t *)realloc(pr, pcap * sizeof(uint32_t));
            if (!pr) abort();
        }
        pr[psz++] = p;

        uint32_t t = p, ds = 0;
        while (t > 0) { ds += t % 10; t /= 10; }
        uint32_t r = p % ds;
        if (A161973_small_prime(r)) {
            if (rsz == rcap) {
                rcap = rcap ? rcap * 2 : 256;
                res = (uint32_t *)realloc(res, rcap * sizeof(uint32_t));
                if (!res) abort();
            }
            res[rsz++] = r;
        }
    }
    return (seq_t)res[(size_t)n - 1];
}
