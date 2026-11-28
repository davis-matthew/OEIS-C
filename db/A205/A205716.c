/*
 * A205716  prime(k)-prime(j), where the pairs (k,j) are given by A205712 and
 *          A205713.
 * https://oeis.org/A205716
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, changed
 * Formula:   a(n) = prime(k)-prime(j) where (k,j) is the n-th pair with j<k,
 *            prime(k)==prime(j) (mod 9), ordered by k then j (search)
 * Range:     u8 n <= 65, u16 n <= 65, u32 n <= 65, u64 n <= 65, u128 n <= 65,
 *            big any n
 * Validated: partial, pass, 65 terms through n = 65 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/is_prime_u64.h"

static uint64_t *A205716_cum = NULL;   /* cumulative term count through prime index */
static uint64_t *A205716_pr = NULL;    /* primes */
static unsigned char *A205716_res = NULL;
static size_t A205716_cnt = 0, A205716_cap = 0;
static uint64_t *A205716_lst[9];       /* primes by residue class */
static size_t A205716_lcnt[9], A205716_lcap[9];
static uint64_t A205716_last = 1;

seq_t a(idx_t n)
{
    while (A205716_cnt == 0 || A205716_cum[A205716_cnt - 1] < (uint64_t)n) {
        uint64_t c = A205716_last + 1;
        while (!is_prime_u64(c)) ++c;
        A205716_last = c;
        if (A205716_cnt + 1 > A205716_cap) {
            A205716_cap = A205716_cap ? A205716_cap * 2 : 256;
            A205716_cum = (uint64_t *)realloc(A205716_cum, A205716_cap * sizeof(uint64_t));
            A205716_pr = (uint64_t *)realloc(A205716_pr, A205716_cap * sizeof(uint64_t));
            A205716_res = (unsigned char *)realloc(A205716_res, A205716_cap);
            if (!A205716_cum || !A205716_pr || !A205716_res) exit(EXIT_FAILURE);
        }
        unsigned r = (unsigned)(c % 9);
        uint64_t prev = A205716_cnt ? A205716_cum[A205716_cnt - 1] : 0;
        A205716_cum[A205716_cnt] = prev + (uint64_t)A205716_lcnt[r];
        A205716_pr[A205716_cnt] = c;
        A205716_res[A205716_cnt] = (unsigned char)r;
        if (A205716_lcnt[r] + 1 > A205716_lcap[r]) {
            A205716_lcap[r] = A205716_lcap[r] ? A205716_lcap[r] * 2 : 64;
            A205716_lst[r] = (uint64_t *)realloc(A205716_lst[r], A205716_lcap[r] * sizeof(uint64_t));
            if (!A205716_lst[r]) exit(EXIT_FAILURE);
        }
        A205716_lst[r][A205716_lcnt[r]++] = c;
        A205716_cnt++;
    }
    size_t lo = 0, hi = A205716_cnt - 1;
    while (lo < hi) {
        size_t mid = (lo + hi) >> 1;
        if (A205716_cum[mid] >= (uint64_t)n) hi = mid; else lo = mid + 1;
    }
    uint64_t prev = lo ? A205716_cum[lo - 1] : 0;
    uint64_t off = (uint64_t)n - prev - 1;
    return (seq_t)(A205716_pr[lo] - A205716_lst[A205716_res[lo]][off]);
}
