/*
 * A289055  Triangle read by rows: T(n,k) = (k+1)*A028815(n) for 0 <= k <= n.
 * https://oeis.org/A289055
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl, less
 * Formula:   T(n,k) = (k+1)*A028815(n), 0<=k<=n, read by rows; A028815(0)=2,
 *            A028815(n)=prime(n)+1
 * Range:     u8 n <= 62, u16 n <= 1325, u32 n <= 1325, u64 n <= 1325,
 *            u128 n <= 1325, big any n
 * Validated: full, pass, 1326 terms through n = 1325 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t *A028815_pc = NULL;
static size_t A028815_len = 0;
static size_t A028815_cap = 0;
static uint64_t A028815_next = 2;

static uint64_t A028815_prime(uint64_t n)
{
    while (A028815_len < (size_t)n) {
        if (A028815_len == A028815_cap) {
            size_t nc = A028815_cap ? A028815_cap * 2 : 16;
            uint64_t *t = (uint64_t *)realloc(A028815_pc, nc * sizeof(uint64_t));
            if (!t) abort();
            A028815_pc = t;
            A028815_cap = nc;
        }
        for (;;) {
            bool ok = true;
            uint64_t c = A028815_next;
            for (size_t i = 0; i < A028815_len; ++i) {
                uint64_t p = A028815_pc[i];
                if (p * p > c) break;
                if (c % p == 0) { ok = false; break; }
            }
            A028815_next++;
            if (ok) { A028815_pc[A028815_len++] = c; break; }
        }
    }
    return A028815_pc[n - 1];
}

seq_t a(idx_t n)
{
    /* largest r with r(r+1)/2 <= n */
    uint64_t lo = 0, hi = 6074000999ULL + 1;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo + 1) / 2;
        unsigned __int128 t = (unsigned __int128)mid * (mid + 1) / 2;
        if (t <= (unsigned __int128)n) lo = mid; else hi = mid - 1;
    }
    uint64_t r = lo;
    uint64_t k = (uint64_t)(n - (idx_t)((unsigned __int128)r * (r + 1) / 2));
    seq_t base = (r == 0) ? (seq_t)2 : (seq_t)(A028815_prime(r) + 1);
    return ((seq_t)k + 1) * base;
}
