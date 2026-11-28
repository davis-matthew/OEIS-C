/*
 * A340680  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A007814(1+i) = A007814(1+j) and A292251(i) = A292251(j), for
 *          all i, j >= 1.
 * https://oeis.org/A340680
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth sequence transform of the pair
 *            [A007814(1+n), A292251(n)]; computed by assigning labels in
 *            order of first occurrence of each pair for i = 1..n
 * Range:     u8 n <= 65537, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   factor_u64, next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/factor_u64.h"
#include "../utils/next_prime.h"

static uint64_t A292251_pair_b(uint64_t n)
{
    if (n == 1) return 0;
    uint64_t primes[64];
    uint64_t exps[64];
    size_t cnt = 0;
    factor_u64(n, primes, exps, &cnt);
    uint64_t prod = 1;
    for (size_t i = 0; i < cnt; ++i) {
        uint64_t np = next_prime(primes[i]);
        for (uint64_t k = 0; k < exps[i]; ++k) prod *= np;
    }
    uint64_t v = (prod + 1) / 2;
    uint64_t c = 0;
    if (v == 0) return 0;
    while (v % 3 == 0) { c++; v /= 3; }
    return c;
}

static uint64_t A007814_pair_a(uint64_t n)
{
    uint64_t c = 0;
    while ((n & 1) == 0) { c++; n >>= 1; }
    return c;
}

static uint32_t *g_labels = NULL;
static uint64_t g_done = 0, g_cap = 0;
static uint64_t *g_pa = NULL, *g_pb = NULL;
static size_t g_np = 0, g_pcap = 0;

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    if (N > g_cap) {
        uint64_t nc = g_cap ? g_cap : 1024;
        while (nc < N) nc *= 2;
        g_labels = (uint32_t *)realloc(g_labels, nc * sizeof(uint32_t));
        g_cap = nc;
    }
    while (g_done < N) {
        uint64_t i = g_done + 1;
        uint64_t x = A007814_pair_a(i + 1);
        uint64_t y = A292251_pair_b(i);
        size_t k;
        for (k = 0; k < g_np; ++k)
            if (g_pa[k] == x && g_pb[k] == y) break;
        if (k == g_np) {
            if (g_np == g_pcap) {
                g_pcap = g_pcap ? g_pcap * 2 : 256;
                g_pa = (uint64_t *)realloc(g_pa, g_pcap * sizeof(uint64_t));
                g_pb = (uint64_t *)realloc(g_pb, g_pcap * sizeof(uint64_t));
            }
            g_pa[g_np] = x;
            g_pb[g_np] = y;
            g_np++;
        }
        g_labels[i - 1] = (uint32_t)(k + 1);
        g_done = i;
    }
    return (seq_t)g_labels[N - 1];
}
