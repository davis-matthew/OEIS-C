/*
 * A282700  Primes missing from A086527.
 * https://oeis.org/A282700
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th prime that is not a sum A055265(k)+A055265(k+1)
 *            (A055265 greedy: a(1)=1, a(k)=least unused with prime sum);
 *            computed by search
 * Range:     u8 n <= 3, u16 n <= 51, u32 n <= 51, u64 n <= 51, u128 n <= 51,
 *            big any n
 * Validated: partial, pass, 51 terms through n = 51 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>

static uint64_t *A282700_s = NULL;
static size_t A282700_len = 0, A282700_cap = 0;
static unsigned char *A282700_used = NULL;
static size_t A282700_ucap = 0;
static unsigned char *A282700_sum = NULL;
static size_t A282700_scap = 0;
static size_t A282700_minun = 2;
static uint64_t *A282700_miss = NULL;
static size_t A282700_mlen = 0, A282700_mcap = 0;
static uint64_t A282700_scanned = 1;

static bool A282700_isprime(uint64_t m)
{
    if (m < 2) return false;
    if (m < 4) return true;
    if (m % 2 == 0) return false;
    for (uint64_t d = 3; d * d <= m; d += 2)
        if (m % d == 0) return false;
    return true;
}

static void A282700_ensure_used(size_t need)
{
    if (need <= A282700_ucap) return;
    size_t nc = A282700_ucap ? A282700_ucap : 1024;
    while (nc < need) nc *= 2;
    A282700_used = (unsigned char *)realloc(A282700_used, nc);
    memset(A282700_used + A282700_ucap, 0, nc - A282700_ucap);
    A282700_ucap = nc;
}

static void A282700_ensure_sum(size_t need)
{
    if (need <= A282700_scap) return;
    size_t nc = A282700_scap ? A282700_scap : 1024;
    while (nc < need) nc *= 2;
    A282700_sum = (unsigned char *)realloc(A282700_sum, nc);
    memset(A282700_sum + A282700_scap, 0, nc - A282700_scap);
    A282700_scap = nc;
}

static void A282700_step(void)
{
    if (A282700_len == 0) {
        A282700_cap = 1024;
        A282700_s = (uint64_t *)malloc(A282700_cap * sizeof(uint64_t));
        A282700_ensure_used(1024);
        A282700_ensure_sum(1024);
        A282700_s[0] = 1;
        A282700_used[1] = 1;
        A282700_len = 1;
        A282700_minun = 2;
        return;
    }
    if (A282700_len + 1 > A282700_cap) {
        A282700_cap *= 2;
        A282700_s = (uint64_t *)realloc(A282700_s, A282700_cap * sizeof(uint64_t));
    }
    uint64_t prev = A282700_s[A282700_len - 1];
    size_t c = A282700_minun;
    for (;;) {
        A282700_ensure_used(c + 1);
        if (!A282700_used[c] && A282700_isprime(prev + (uint64_t)c)) break;
        c++;
    }
    A282700_s[A282700_len++] = (uint64_t)c;
    A282700_used[c] = 1;
    A282700_ensure_sum((size_t)(prev + c + 1));
    A282700_sum[prev + c] = 1;
    while (A282700_used[A282700_minun]) {
        A282700_minun++;
        A282700_ensure_used(A282700_minun + 1);
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    size_t k = (size_t)n;
    if (A282700_len == 0) A282700_step();
    for (;;) {
        /* all future sums exceed minun, so primes <= minun are decided */
        uint64_t lim = (uint64_t)A282700_minun;
        while (A282700_scanned < lim) {
            uint64_t p = ++A282700_scanned;
            if (!A282700_isprime(p)) continue;
            A282700_ensure_sum((size_t)(p + 1));
            if (!A282700_sum[p]) {
                if (A282700_mlen + 1 > A282700_mcap) {
                    A282700_mcap = A282700_mcap ? A282700_mcap * 2 : 256;
                    A282700_miss = (uint64_t *)realloc(A282700_miss, A282700_mcap * sizeof(uint64_t));
                }
                A282700_miss[A282700_mlen++] = p;
            }
        }
        if (k <= A282700_mlen) return (seq_t)A282700_miss[k - 1];
        for (int i = 0; i < 500; i++) A282700_step();
    }
}
