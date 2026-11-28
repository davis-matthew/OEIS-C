/*
 * A072584  a(n) = A000040(A072583(n)).
 * https://oeis.org/A072584
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, easy
 * Formula:   a(n) = prime(A072583(n)); A072583 = numbers k whose binary
 *            ones/zeros counts both differ from those of prime(k); found by
 *            search with trial-division primes
 * Range:     u8 n <= 25, u16 n <= 3631, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t *s_pr = NULL;
static size_t s_pn = 0, s_pcap = 0;
static uint64_t s_cand = 3;

static uint64_t s_prime_k(uint64_t k)
{
    if (s_pn == 0) {
        s_pcap = 1024;
        s_pr = (uint64_t *)malloc(s_pcap * sizeof(uint64_t));
        if (!s_pr) abort();
        s_pr[s_pn++] = 2;
    }
    while (s_pn < k) {
        uint64_t p = s_cand;
        bool ok = true;
        for (size_t i = 0; i < s_pn; i++) {
            uint64_t q = s_pr[i];
            if (q * q > p) break;
            if (p % q == 0) { ok = false; break; }
        }
        s_cand = p + 2;
        if (!ok) continue;
        if (s_pn == s_pcap) {
            s_pcap *= 2;
            s_pr = (uint64_t *)realloc(s_pr, s_pcap * sizeof(uint64_t));
            if (!s_pr) abort();
        }
        s_pr[s_pn++] = p;
    }
    return s_pr[k - 1];
}

static uint64_t *s_res = NULL;
static size_t s_rn = 0, s_rcap = 0;
static uint64_t s_k = 0;

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    while (s_rn < (size_t)n) {
        ++s_k;
        uint64_t k = s_k;
        uint64_t p = s_prime_k(k);
        int ok_ = __builtin_popcountll(k);
        int zk = (64 - __builtin_clzll(k)) - ok_;
        int op = __builtin_popcountll(p);
        int zp = (64 - __builtin_clzll(p)) - op;
        if (ok_ != op && ok_ != zp && zk != op && zk != zp) {
            if (s_rn == s_rcap) {
                s_rcap = s_rcap ? s_rcap * 2 : 1024;
                s_res = (uint64_t *)realloc(s_res, s_rcap * sizeof(uint64_t));
                if (!s_res) abort();
            }
            s_res[s_rn++] = p;
        }
    }
    return (seq_t)s_res[n - 1];
}
