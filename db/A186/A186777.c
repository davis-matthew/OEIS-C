/*
 * A186777  Solutions x of the equation A064380(x)-A000010(x)=1 in integers
 *          x>=2.
 * https://oeis.org/A186777
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th x >= 2 with A064380(x) - A000010(x) = 1; found by a
 *            sieve-backed search, with A064380 counted by inclusion-exclusion
 *            over prime valuations
 * Range:     u8 n <= 12, u16 n <= 796, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdbool.h>

static idx_t *A186777_terms = NULL;
static size_t A186777_cnt = 0, A186777_cap = 0;
static idx_t A186777_scanned = 1;
static uint32_t *A186777_spf = NULL;
static idx_t A186777_lim = 0;

static idx_t A186777_N;
static idx_t A186777_pr[24];
static idx_t A186777_ex[24];
static int A186777_pc;

static void A186777_grow(void)
{
    idx_t nl = A186777_lim ? A186777_lim * 2 : (idx_t)1 << 16;
    if (A186777_spf) free(A186777_spf);
    A186777_spf = (uint32_t *)calloc((size_t)nl + 1, sizeof(uint32_t));
    A186777_lim = nl;
    for (idx_t i = 2; i * i <= nl; i++) {
        if (A186777_spf[i] == 0) {
            for (idx_t j = i * i; j <= nl; j += i)
                if (A186777_spf[j] == 0) A186777_spf[j] = (uint32_t)i;
        }
    }
    for (idx_t i = 2; i <= nl; i++)
        if (A186777_spf[i] == 0) A186777_spf[i] = (uint32_t)i;
}

static bool A186777_inS(idx_t j, idx_t e)
{
    return (j & e) == 0;
}

static long long A186777_dfs(int i, idx_t d)
{
    if (i == A186777_pc) return (long long)(A186777_N / d);
    idx_t p = A186777_pr[i];
    idx_t e = A186777_ex[i];
    long long sum = 0;
    idx_t pw = 1;
    for (idx_t j = 0;; j++) {
        long long c;
        if (j == 0) c = 1;
        else c = (A186777_inS(j, e) ? 1 : 0) - (A186777_inS(j - 1, e) ? 1 : 0);
        idx_t cur = d * pw;
        if (c != 0) sum += c * A186777_dfs(i + 1, cur);
        if (cur > A186777_N / p) break;
        pw *= p;
    }
    return sum;
}

static bool A186777_test(idx_t x)
{
    idx_t m = x;
    A186777_pc = 0;
    long long phi = 1;
    while (m > 1) {
        idx_t p = A186777_spf[m];
        idx_t e = 0;
        phi *= (long long)(p - 1);
        while (m % p == 0) {
            m /= p;
            e++;
            if (e > 1) phi *= (long long)p;
        }
        A186777_pr[A186777_pc] = p;
        A186777_ex[A186777_pc] = e;
        A186777_pc++;
    }
    A186777_N = x - 1;
    long long cnt = A186777_dfs(0, 1);
    return cnt - phi == 1;
}

seq_t a(idx_t n)
{
    while (A186777_cnt < n) {
        if (A186777_scanned + 1 > A186777_lim) A186777_grow();
        idx_t x = ++A186777_scanned;
        if (A186777_test(x)) {
            if (A186777_cnt == A186777_cap) {
                A186777_cap = A186777_cap ? A186777_cap * 2 : 1024;
                A186777_terms = (idx_t *)realloc(A186777_terms, A186777_cap * sizeof(idx_t));
            }
            A186777_terms[A186777_cnt++] = x;
        }
    }
    return (seq_t)A186777_terms[n - 1];
}
