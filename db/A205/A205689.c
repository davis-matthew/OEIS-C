/*
 * A205689  Prime(A205685(n)), the n-th number s(j) such that 5 divides
 *          s(k)-s(j), where the pairs (k,j) are given by A205684 and A205685.
 * https://oeis.org/A205689
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (prime(k) - prime(j))/5, where k = A205684(n) and j =
 *            A205685(n); the (k,j) pairs list, for k = 2,3,..., each j < k
 *            with prime(j) == prime(k) (mod 5) in ascending order. Primes are
 *            generated incrementally and the pairs are counted
 * Range:     u8 n <= 80, u16 n <= 80, u32 n <= 80, u64 n <= 80, u128 n <= 80,
 *            big any n
 * Validated: partial, pass, 80 terms through n = 80 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

static uint32_t *A205689_pr = NULL;      /* primes */
static uint64_t *A205689_cum = NULL;     /* cum[k-1] = number of pairs with first index <= k */
static uint32_t *A205689_lists[5] = {NULL, NULL, NULL, NULL, NULL};
static size_t A205689_lcnt[5] = {0, 0, 0, 0, 0};
static size_t A205689_lcap[5] = {0, 0, 0, 0, 0};
static size_t A205689_sz = 0, A205689_cap = 0;

static void A205689_extend(void)
{
    uint32_t p;
    if (A205689_sz == A205689_cap) {
        A205689_cap = A205689_cap ? A205689_cap * 2 : 64;
        A205689_pr = (uint32_t *)realloc(A205689_pr, A205689_cap * sizeof(uint32_t));
        A205689_cum = (uint64_t *)realloc(A205689_cum, A205689_cap * sizeof(uint64_t));
        if (!A205689_pr || !A205689_cum) abort();
    }
    if (A205689_sz == 0) p = 2;
    else {
        p = A205689_pr[A205689_sz - 1] + (A205689_sz == 1 ? 1 : 2);
        for (;; p += 2) {
            bool ok = true;
            for (size_t i = 0; i < A205689_sz; ++i) {
                uint32_t q = A205689_pr[i];
                if ((uint64_t)q * q > p) break;
                if (p % q == 0) { ok = false; break; }
            }
            if (ok) break;
        }
    }
    A205689_pr[A205689_sz] = p;
    unsigned r = p % 5U;
    uint64_t prev = A205689_sz ? A205689_cum[A205689_sz - 1] : 0;
    A205689_cum[A205689_sz] = prev + A205689_lcnt[r];
    if (A205689_lcnt[r] == A205689_lcap[r]) {
        A205689_lcap[r] = A205689_lcap[r] ? A205689_lcap[r] * 2 : 16;
        A205689_lists[r] = (uint32_t *)realloc(A205689_lists[r], A205689_lcap[r] * sizeof(uint32_t));
        if (!A205689_lists[r]) abort();
    }
    A205689_lists[r][A205689_lcnt[r]++] = (uint32_t)(A205689_sz + 1);
    ++A205689_sz;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    while (A205689_sz == 0 || A205689_cum[A205689_sz - 1] < (uint64_t)n) A205689_extend();
    size_t lo = 0, hi = A205689_sz - 1;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (A205689_cum[mid] >= (uint64_t)n) hi = mid; else lo = mid + 1;
    }
    uint64_t before = lo ? A205689_cum[lo - 1] : 0;
    size_t t = (size_t)((uint64_t)n - before - 1);
    unsigned r = A205689_pr[lo] % 5U;
    uint32_t j = A205689_lists[r][t];
    uint32_t pk = A205689_pr[lo];
    uint32_t pj = A205689_pr[j - 1];
    return (seq_t)((pk - pj) / 5U);
}
