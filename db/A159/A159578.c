/*
 * A159578  Dividend associated with A116536.
 * https://oeis.org/A159578
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = A002110(A051838(n)); A051838 found by search over k
 *            testing (sum of first k primes) | (product of first k primes)
 * Range:     u8 n <= 2, u16 n <= 2, u32 n <= 3, u64 n <= 4, u128 n <= 5,
 *            big any n
 * Validated: full, pass, 80 terms through n = 80 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static uint32_t *A159578_pr = NULL;
static size_t A159578_np = 0;
static uint64_t *A159578_ks = NULL;
static size_t A159578_len = 0, A159578_cap = 0;
static size_t A159578_k = 0;
static uint64_t A159578_sum = 0;

static bool A159578_init(void)
{
    const size_t L = 3000000;
    uint8_t *c;
    size_t i, j;
    if (A159578_pr) return true;
    c = (uint8_t *)calloc(L + 1, 1);
    if (!c) return false;
    A159578_pr = (uint32_t *)malloc(250000 * sizeof(uint32_t));
    if (!A159578_pr) { free(c); return false; }
    for (i = 2; i * i <= L; i++)
        if (!c[i])
            for (j = i * i; j <= L; j += i) c[j] = 1;
    for (i = 2; i <= L; i++)
        if (!c[i]) A159578_pr[A159578_np++] = (uint32_t)i;
    free(c);
    return true;
}

static uint64_t A159578_kth(idx_t n)
{
    if (!A159578_init()) return 0;
    while (A159578_len < (size_t)n) {
        uint32_t pk;
        uint64_t rem;
        bool ok = true;
        size_t i;
        A159578_k++;
        pk = A159578_pr[A159578_k - 1];
        A159578_sum += pk;
        rem = A159578_sum;
        for (i = 0; i < A159578_np; i++) {
            uint64_t q = A159578_pr[i];
            if (q * q > rem) break;
            if (rem % q == 0) {
                rem /= q;
                if (rem % q == 0 || q > pk) { ok = false; break; }
            }
        }
        if (ok && rem > 1 && rem > pk) ok = false;
        if (ok) {
            if (A159578_len == A159578_cap) {
                A159578_cap = A159578_cap ? A159578_cap * 2 : 16;
                A159578_ks = (uint64_t *)realloc(A159578_ks, A159578_cap * sizeof(uint64_t));
                if (!A159578_ks) return 0;
            }
            A159578_ks[A159578_len++] = A159578_k;
        }
    }
    return A159578_ks[n - 1];
}

seq_t a(idx_t n)
{
    seq_t r = 1;
    uint64_t k = A159578_kth(n), i;
    for (i = 0; i < k; i++) r *= (seq_t)A159578_pr[i];
    return r;
}
