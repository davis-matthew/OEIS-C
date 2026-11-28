/*
 * A188592  Places of records of A188550.
 * https://oeis.org/A188592
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = n-th index m (m>=4) where A188550(m) exceeds all earlier
 *            A188550 values; found by incremental scan with an spf sieve and
 *            divisor-count pruning
 * Range:     u8 n <= 10, u16 n <= 25, u32 n <= 32, u64 n <= 32, u128 n <= 32,
 *            big any n
 * Validated: partial, pass, 32 terms through n = 32 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint32_t *A188592_spf = 0;
static uint64_t A188592_spf_size = 0;
static uint64_t *A188592_rec = 0;
static uint64_t A188592_cnt = 0, A188592_cap = 0;
static uint64_t A188592_next = 4;
static uint64_t A188592_R = 0;

static void A188592_grow(uint64_t need)
{
    if (need < A188592_spf_size) return;
    uint64_t S = A188592_spf_size ? A188592_spf_size : 1024;
    while (S <= need) S *= 2;
    free(A188592_spf);
    A188592_spf = (uint32_t *)calloc((size_t)S + 1, sizeof(uint32_t));
    for (uint64_t i = 2; i <= S; i++) {
        if (A188592_spf[i] == 0) {
            for (uint64_t j = i; j <= S; j += i)
                if (A188592_spf[j] == 0) A188592_spf[j] = (uint32_t)i;
        }
    }
    A188592_spf_size = S;
}

static uint64_t A188592_isqrt(uint64_t n)
{
    uint64_t r = 0;
    uint64_t lo = 0, hi = 4294967296ULL;
    while (lo < hi) {
        uint64_t mid = (lo + hi + 1) >> 1;
        if (mid * mid <= n) lo = mid; else hi = mid - 1;
    }
    r = lo;
    return r;
}

/* f(n) if it exceeds R, else something <= R */
static uint64_t A188592_f(uint64_t n, uint64_t R)
{
    uint64_t best = R;
    uint64_t sq = A188592_isqrt(n);
    uint64_t divs[4096];
    for (uint64_t k = 2; k <= sq; k++) {
        uint64_t m = n - k;
        if (m <= 1) continue;
        uint64_t pr[20]; int ex[20]; int c = 0;
        uint64_t t = m, tau = 1;
        while (t > 1) {
            uint64_t p = A188592_spf[t];
            int e = 0;
            while (t % p == 0) { t /= p; e++; }
            pr[c] = p; ex[c] = e; c++;
            tau *= (uint64_t)(e + 1);
        }
        if (tau - 1 <= best) continue;
        size_t nd = 1;
        divs[0] = 1;
        for (int i = 0; i < c; i++) {
            size_t cur = nd;
            uint64_t pw = 1;
            for (int e = 1; e <= ex[i]; e++) {
                pw *= pr[i];
                for (size_t j = 0; j < cur; j++)
                    divs[nd++] = divs[j] * pw;
            }
        }
        uint64_t cnt = 0;
        for (size_t j = 0; j < nd; j++) {
            uint64_t d = divs[j];
            if (d > 1 && (n - d) % k == 0) cnt++;
        }
        if (cnt > best) best = cnt;
    }
    return best;
}

seq_t a(idx_t n)
{
    while (A188592_cnt < (uint64_t)n) {
        uint64_t m = A188592_next++;
        A188592_grow(m + 1);
        uint64_t v = A188592_f(m, A188592_R);
        if (v > A188592_R) {
            A188592_R = v;
            if (A188592_cnt == A188592_cap) {
                A188592_cap = A188592_cap ? A188592_cap * 2 : 64;
                A188592_rec = (uint64_t *)realloc(A188592_rec, A188592_cap * sizeof(uint64_t));
            }
            A188592_rec[A188592_cnt++] = m;
        }
    }
    return (seq_t)A188592_rec[n - 1];
}
