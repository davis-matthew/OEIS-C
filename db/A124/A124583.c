/*
 * A124583  Duplicate of A083371.
 * https://oeis.org/A124583
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = n-th prime p such that nextprime(p) - p >= 8 (duplicate
 *            of A083371); computed by incremental prime search with caching
 * Range:     i8 n <= 2, i16 n <= 53, i32 n <= 53, i64 n <= 53, i128 n <= 53,
 *            big any n
 * Validated: partial, pass, 53 terms through n = 53 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include "../utils/mem.h"

static uint64_t *A124583_primes = NULL;
static size_t A124583_pcap = 0;
static size_t A124583_plen = 0;
static uint64_t A124583_last = 2;

static void A124583_add_prime(uint64_t p) {
    if (A124583_plen == A124583_pcap) {
        size_t nc = A124583_pcap ? A124583_pcap << 1 : 16;
        uint64_t *t = (uint64_t *)realloc(A124583_primes, nc * sizeof(uint64_t));
        A124583_primes = t;
        A124583_pcap = nc;
    }
    A124583_primes[A124583_plen++] = p;
}

static uint64_t A124583_next_prime(void) {
    uint64_t cand = A124583_last + 1;
    if ((cand & 1u) == 0) cand++;
    for (;;) {
        bool isp = true;
        for (size_t i = 0; i < A124583_plen; ++i) {
            uint64_t p = A124583_primes[i];
            if (p > cand / p) break;
            if (cand % p == 0) { isp = false; break; }
        }
        if (isp) {
            A124583_last = cand;
            A124583_add_prime(cand);
            return cand;
        }
        cand += 2;
    }
}

static seq_t *A124583_cache = NULL;
static size_t A124583_ccap = 0;
static size_t A124583_clen = 0;

seq_t a(idx_t n) {
    static bool ready = false;
    if (!ready) {
        A124583_pcap = 16;
        A124583_primes = (uint64_t *)malloc(A124583_pcap * sizeof(uint64_t));
        A124583_add_prime(2);
        A124583_ccap = 16;
        A124583_cache = mem_new(seq_t, A124583_ccap);
        ready = true;
    }
    if (n == 0) return 0;
    while (A124583_clen < (size_t)n) {
        uint64_t prev = A124583_last;
        uint64_t next = A124583_next_prime();
        if (next - prev >= 8) {
            if (A124583_clen == A124583_ccap) {
                size_t nc = A124583_ccap << 1;
                A124583_cache = mem_resize(seq_t, A124583_cache, nc);
                A124583_ccap = nc;
            }
            A124583_cache[A124583_clen++] = (seq_t)prev;
        }
    }
    return A124583_cache[(size_t)n - 1];
}
