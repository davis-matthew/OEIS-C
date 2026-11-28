/*
 * A293224  Restricted growth sequence transform of A293222, a product formed
 *          from the 2-digits present in the ternary expansions of proper
 *          divisors of n.
 * https://oeis.org/A293224
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = RGS transform of A293222, where A293222(n) =
 *            Product_{d|n, d<n} A019565(A289814(d)); a(n) = index of first
 *            occurrence of A293222(n) among values, numbered from 1 (computed
 *            via exponent vectors over prime positions, sieve + hash)
 * Range:     u8 n <= 689, u16 n <= 19683, u32 n <= 19683, u64 n <= 19683,
 *            u128 n <= 19683, big any n
 * Validated: full, pass, 19683 terms through n = 19683 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define A293224_P 24

static uint32_t *A293224_res = 0;
static idx_t A293224_cap = 0;

static void A293224_build(idx_t N)
{
    size_t n = (size_t)N;
    uint16_t *vec = (uint16_t *)calloc((n + 1) * A293224_P, sizeof(uint16_t));
    uint32_t *res = (uint32_t *)calloc(n + 1, sizeof(uint32_t));
    size_t tsz = 1;
    while (tsz < 2 * n + 2) tsz <<= 1;
    uint32_t *tab = (uint32_t *)calloc(tsz, sizeof(uint32_t));
    size_t d, m;
    for (d = 1; d <= n; d++) {
        int pos[A293224_P];
        int cnt = 0, p = 0;
        size_t t = d;
        while (t > 0) {
            if (t % 3 == 2) pos[cnt++] = p;
            t /= 3;
            p++;
        }
        if (cnt == 0) continue;
        for (m = 2 * d; m <= n; m += d) {
            uint16_t *v = vec + m * A293224_P;
            for (int i = 0; i < cnt; i++) v[pos[i]]++;
        }
    }
    uint32_t next = 0;
    for (m = 1; m <= n; m++) {
        uint16_t *v = vec + m * A293224_P;
        uint64_t h = 1469598103934665603ULL;
        for (int i = 0; i < A293224_P; i++) {
            h ^= v[i];
            h *= 1099511628211ULL;
        }
        size_t s = (size_t)(h ^ (h >> 29)) & (tsz - 1);
        for (;;) {
            if (tab[s] == 0) {
                tab[s] = (uint32_t)m;
                res[m] = ++next;
                break;
            }
            size_t k = tab[s];
            if (memcmp(vec + k * A293224_P, v, A293224_P * sizeof(uint16_t)) == 0) {
                res[m] = res[k];
                break;
            }
            s = (s + 1) & (tsz - 1);
        }
    }
    free(vec);
    free(tab);
    if (A293224_res) free(A293224_res);
    A293224_res = res;
    A293224_cap = N;
}

seq_t a(idx_t n)
{
    if (n > A293224_cap) {
        idx_t N = A293224_cap * 2;
        if (N < n) N = n;
        if (N < 1024) N = 1024;
        A293224_build(N);
    }
    return (seq_t)A293224_res[n];
}
