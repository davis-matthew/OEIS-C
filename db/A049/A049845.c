/*
 * A049845  a(n) = Sum_{m=2..n, k=1..m-1} T(m,k), array T as in A049843.
 * https://oeis.org/A049845
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{m=2..n} Sum_{k=1..m-1} T(m,k), T(m,k) = number of
 *            nonzero remainders in the Euclidean algorithm on prime(m),
 *            prime(k)
 * Range:     u8 n <= 15, u16 n <= 44, u32 n <= 44, u64 n <= 44, u128 n <= 44,
 *            big any n
 * Validated: partial, pass, 43 terms through n = 44 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"

static uint64_t *A049845_pr = NULL;
static size_t A049845_psz = 0, A049845_pcap = 0;

static uint64_t A049845_prime(size_t k)
{
    while (A049845_psz < k) {
        uint64_t c;
        if (A049845_psz == 0) c = 2;
        else if (A049845_psz == 1) c = 3;
        else {
            c = A049845_pr[A049845_psz - 1] + 2;
            for (;; c += 2) {
                bool ok = true;
                for (size_t i = 1; i < A049845_psz; ++i) {
                    uint64_t q = A049845_pr[i];
                    if (q * q > c) break;
                    if (c % q == 0) { ok = false; break; }
                }
                if (ok) break;
            }
        }
        if (A049845_psz == A049845_pcap) {
            A049845_pcap = A049845_pcap ? A049845_pcap * 2 : 64;
            A049845_pr = (uint64_t *)realloc(A049845_pr, A049845_pcap * sizeof(uint64_t));
            if (!A049845_pr) abort();
        }
        A049845_pr[A049845_psz++] = c;
    }
    return A049845_pr[k - 1];
}

static seq_t *A049845_cache = NULL;   /* cache[i] = a(i+2) */
static size_t A049845_csz = 0, A049845_ccap = 0;

seq_t a(idx_t n)
{
    if (n < 2) return 0;
    while (A049845_csz < (size_t)(n - 1)) {
        size_t m = A049845_csz + 2;
        uint64_t pm = A049845_prime(m);
        uint64_t row = 0;
        for (size_t k = 1; k < m; ++k) {
            uint64_t x = pm, y = A049845_prime(k);
            while (y != 0) {
                uint64_t r = x % y;
                x = y;
                y = r;
                if (r != 0) ++row;
            }
        }
        seq_t prev = A049845_csz ? A049845_cache[A049845_csz - 1] : (seq_t)0;
        if (A049845_csz >= A049845_ccap) {
            A049845_ccap = A049845_ccap ? A049845_ccap * 2 : 64;
            A049845_cache = mem_resize(seq_t, A049845_cache, A049845_ccap);
        }
        A049845_cache[A049845_csz++] = prev + (seq_t)row;
    }
    return A049845_cache[(size_t)(n - 2)];
}
