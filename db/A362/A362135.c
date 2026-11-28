/*
 * A362135  Indices of novel terms in A360179.
 * https://oeis.org/A362135
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   let b = A360179 (b(1)=1; if b(m-1) is novel then b(m)=d(b(m-1)),
 *            else b(m)=b(m-1)+d(u), u = smallest unstarred prior term, then
 *            starred). a(n) = k where b(k) is the last term of row n, i.e.
 *            the n-th index k with b(k+1) <= b(k). Computed by direct
 *            simulation with counting tables
 * Range:     u8 n <= 42, u16 n <= 798, u32 n <= 58188, u64 n <= 58188,
 *            u128 n <= 58188, big any n
 * Validated: full, pass, 58188 terms through n = 58188 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

static uint8_t  *A362135_seen = NULL;
static uint32_t *A362135_ucnt = NULL;
static uint32_t *A362135_dv   = NULL;
static size_t    A362135_cap  = 0;

static void A362135_ensure(uint64_t v)
{
    if ((size_t)v < A362135_cap) return;
    size_t nc = A362135_cap ? A362135_cap : 1024;
    while (nc <= (size_t)v) nc *= 2;
    A362135_seen = (uint8_t *)realloc(A362135_seen, nc * sizeof(uint8_t));
    A362135_ucnt = (uint32_t *)realloc(A362135_ucnt, nc * sizeof(uint32_t));
    A362135_dv   = (uint32_t *)realloc(A362135_dv,   nc * sizeof(uint32_t));
    memset(A362135_seen + A362135_cap, 0, (nc - A362135_cap) * sizeof(uint8_t));
    memset(A362135_ucnt + A362135_cap, 0, (nc - A362135_cap) * sizeof(uint32_t));
    memset(A362135_dv   + A362135_cap, 0, (nc - A362135_cap) * sizeof(uint32_t));
    A362135_cap = nc;
}

static uint64_t A362135_d(uint64_t v)
{
    A362135_ensure(v);
    if (A362135_dv[v]) return A362135_dv[v];
    uint64_t r = 1, m = v;
    for (uint64_t p = 2; p * p <= m; ++p) {
        if (m % p == 0) {
            uint64_t e = 0;
            while (m % p == 0) { m /= p; ++e; }
            r *= (e + 1);
        }
    }
    if (m > 1) r *= 2;
    A362135_dv[v] = (uint32_t)r;
    return r;
}

seq_t a(idx_t n)
{
    static idx_t *ends = NULL;
    static size_t nends = 0, endcap = 0;
    static uint64_t i = 1, cur = 1, lag = 0, minp = ~(uint64_t)0;

    while (nends < (size_t)n) {
        if (i >= 2) {
            A362135_ensure(lag);
            A362135_ucnt[lag]++;
            A362135_seen[lag] = 1;
            if (lag < minp) minp = lag;
        }
        A362135_ensure(cur);
        uint64_t next;
        if (!A362135_seen[cur]) {
            next = A362135_d(cur);
        } else {
            while (A362135_ucnt[minp] == 0) minp++;
            uint64_t u = minp;
            A362135_ucnt[u]--;
            next = cur + A362135_d(u);
        }
        if (next <= cur) {
            if (nends >= endcap) {
                endcap = endcap ? endcap * 2 : 256;
                ends = (idx_t *)realloc(ends, endcap * sizeof(idx_t));
            }
            ends[nends++] = (idx_t)i;
        }
        lag = cur;
        cur = next;
        ++i;
    }
    return (seq_t)ends[n - 1];
}
