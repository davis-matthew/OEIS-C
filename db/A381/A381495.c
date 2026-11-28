/*
 * A381495  a(n) is the number of times n appears in A381466.
 * https://oeis.org/A381495
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = #{k >= 0 : A381466(k) = n}, by direct simulation of
 *            A381466 (a(0)=4; b(k) = b(k-1)+k if gcd(b(k-1),k)=1 else k/gcd)
 *            up to k = 6*n^2, since A381466(k) > sqrt(k/6) means no later k
 *            can give n
 * Range:     u8 n <= 2000, u16 n <= 2000, u32 n <= 2000, u64 n <= 2000,
 *            u128 n <= 2000, big any n
 * Validated: full, pass, 2000 terms through n = 2000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>

static unsigned int *A381495_cnt = NULL;
static uint64_t A381495_cap = 0;
static uint64_t A381495_k = 0;
static uint64_t A381495_cur = 4;

static uint64_t A381495_gcd(uint64_t u, uint64_t v)
{
    if (u == 0) return v;
    if (v == 0) return u;
    int sh = __builtin_ctzll(u | v);
    u >>= __builtin_ctzll(u);
    do {
        v >>= __builtin_ctzll(v);
        if (u > v) { uint64_t t = u; u = v; v = t; }
        v -= u;
    } while (v);
    return u << sh;
}

static void A381495_reset(uint64_t cap)
{
    if (A381495_cnt) free(A381495_cnt);
    A381495_cnt = (unsigned int *)calloc((size_t)cap + 1, sizeof(unsigned int));
    if (!A381495_cnt) abort();
    A381495_cap = cap;
    A381495_k = 0;
    A381495_cur = 4;
    if (cap >= 4) A381495_cnt[4] = 1;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (!A381495_cnt || (uint64_t)n > A381495_cap) {
        uint64_t cap = A381495_cap ? A381495_cap * 2 : 2048;
        if (cap < (uint64_t)n) cap = (uint64_t)n;
        A381495_reset(cap);
    }
    uint64_t limit = 6 * (uint64_t)n * (uint64_t)n + 1;
    uint64_t cur = A381495_cur;
    uint64_t k = A381495_k;
    uint64_t capv = A381495_cap;
    unsigned int *cnt = A381495_cnt;
    while (k < limit) {
        k++;
        uint64_t g = A381495_gcd(cur, k);
        if (g == 1) cur += k;
        else cur = k / g;
        if (cur <= capv) cnt[cur]++;
    }
    A381495_cur = cur;
    A381495_k = k;
    return (seq_t)cnt[(size_t)n];
}
