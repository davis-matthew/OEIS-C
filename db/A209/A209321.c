/*
 * A209321  Indices k for which A209312(k) = 2.
 * https://oeis.org/A209321
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = n-th k such that A209312(k) = 2, where A209312(k) =
 *            number of practical p < k with k-p and k+p both prime or both
 *            practical; computed by a doubling-limit sieve search
 * Range:     u8 n <= 20, u16 n <= 41, u32 n <= 41, u64 n <= 41, u128 n <= 41,
 *            big any n
 * Validated: partial, pass, 41 terms through n = 41 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>

static bool A209321_isPractical(uint64_t n)
{
    if (n == 1) return true;
    if ((n & 1ULL) != 0ULL) return false;
    uint64_t rem = n;
    uint64_t e2 = 0;
    while ((rem & 1ULL) == 0ULL) { rem >>= 1; ++e2; }
    uint64_t sigma = ((uint64_t)1 << (e2 + 1)) - 1;
    uint64_t p = 3;
    while (p * p <= rem) {
        if (rem % p == 0) {
            uint64_t pw = 1, s = 1;
            while (rem % p == 0) { rem /= p; pw *= p; s += pw; }
            if (p > sigma + 1) return false;
            sigma *= s;
        }
        p += 2;
    }
    if (rem > 1) {
        if (rem > sigma + 1) return false;
    }
    return true;
}

static uint64_t *A209321_res = NULL;
static size_t A209321_cnt = 0;
static size_t A209321_cap = 0;
static uint64_t A209321_K = 0;

static void A209321_search(uint64_t K)
{
    uint64_t L = 2 * K + 2;
    unsigned char *isp = (unsigned char *)malloc((size_t)L + 1);
    unsigned char *isq = (unsigned char *)malloc((size_t)L + 1);
    uint64_t *pl = (uint64_t *)malloc(sizeof(uint64_t) * ((size_t)K + 1));
    size_t pc = 0;
    if (!isp || !isq || !pl) { free(isp); free(isq); free(pl); return; }
    for (uint64_t i = 0; i <= L; ++i) { isp[i] = (i >= 2); }
    for (uint64_t i = 2; i * i <= L; ++i)
        if (isp[i])
            for (uint64_t j = i * i; j <= L; j += i) isp[j] = 0;
    for (uint64_t i = 0; i <= L; ++i) {
        isq[i] = (i >= 1) && A209321_isPractical(i);
        if (isq[i] && i <= K) pl[pc++] = i;
    }
    A209321_cnt = 0;
    for (uint64_t k = 1; k <= K; ++k) {
        int c = 0;
        for (size_t i = 0; i < pc; ++i) {
            uint64_t p = pl[i];
            if (p >= k) break;
            uint64_t m1 = k - p, m2 = k + p;
            if ((isp[m1] && isp[m2]) || (isq[m1] && isq[m2])) {
                if (++c > 2) break;
            }
        }
        if (c == 2) {
            if (A209321_cnt == A209321_cap) {
                size_t nc = A209321_cap ? A209321_cap * 2 : 64;
                A209321_res = (uint64_t *)realloc(A209321_res, nc * sizeof(uint64_t));
                A209321_cap = nc;
            }
            A209321_res[A209321_cnt++] = k;
        }
    }
    A209321_K = K;
    free(isp); free(isq); free(pl);
}

seq_t a(idx_t n)
{
    while (A209321_cnt < (size_t)n) {
        uint64_t K = A209321_K ? A209321_K * 2 : 1024;
        A209321_search(K);
        if (A209321_K != K) return 0;
    }
    return (seq_t)A209321_res[(size_t)n - 1];
}
