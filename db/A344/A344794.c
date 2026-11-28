/*
 * A344794  a(n) is the least k such that A344793(k) = n.
 * https://oeis.org/A344794
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k such that A344793(k) = n, where A344793(k) =
 *            #{i<k : 2*prime(i)+prime(k) is prime}; computed by incremental
 *            search with a sieve, memoized
 * Range:     u8 n <= 44, u16 n <= 690, u32 n <= 690, u64 n <= 690,
 *            u128 n <= 690, big any n
 * Validated: full, pass, 691 terms through n = 690 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

static unsigned char *A344794_sv = NULL;
static uint32_t *A344794_pr = NULL;
static size_t A344794_np = 0;
static uint64_t A344794_L = 0;
static uint32_t *A344794_first = NULL;
static size_t A344794_fcap = 0;
static uint64_t A344794_k = 0; /* last processed k */

static void A344794_sieve(uint64_t L)
{
    free(A344794_sv);
    free(A344794_pr);
    A344794_sv = (unsigned char *)malloc((size_t)L + 1);
    if (!A344794_sv) abort();
    memset(A344794_sv, 1, (size_t)L + 1);
    A344794_sv[0] = 0;
    if (L >= 1) A344794_sv[1] = 0;
    for (uint64_t i = 2; i * i <= L; ++i)
        if (A344794_sv[i])
            for (uint64_t j = i * i; j <= L; j += i) A344794_sv[j] = 0;
    size_t c = 0;
    for (uint64_t i = 2; i <= L; ++i) if (A344794_sv[i]) ++c;
    A344794_pr = (uint32_t *)malloc((c + 1) * sizeof(uint32_t));
    if (!A344794_pr) abort();
    size_t m = 0;
    for (uint64_t i = 2; i <= L; ++i) if (A344794_sv[i]) A344794_pr[m++] = (uint32_t)i;
    A344794_np = m;
    A344794_L = L;
}

static void A344794_grow_first(size_t need)
{
    if (need < A344794_fcap) return;
    size_t nc = A344794_fcap ? A344794_fcap : 64;
    while (nc <= need) nc *= 2;
    A344794_first = (uint32_t *)realloc(A344794_first, nc * sizeof(uint32_t));
    if (!A344794_first) abort();
    memset(A344794_first + A344794_fcap, 0, (nc - A344794_fcap) * sizeof(uint32_t));
    A344794_fcap = nc;
}

seq_t a(idx_t n)
{
    if (A344794_L == 0) {
        A344794_sieve(1 << 16);
        A344794_grow_first(64);
    }
    A344794_grow_first((size_t)n);
    while (A344794_first[n] == 0) {
        uint64_t k = A344794_k + 1;
        while (A344794_np < k || 3ULL * A344794_pr[k - 1] > A344794_L)
            A344794_sieve(A344794_L * 2);
        uint64_t p = A344794_pr[k - 1];
        size_t cnt = 0;
        for (uint64_t i = 0; i + 1 < k; ++i)
            cnt += A344794_sv[p + 2ULL * A344794_pr[i]];
        A344794_grow_first(cnt);
        if (A344794_first[cnt] == 0) A344794_first[cnt] = (uint32_t)k;
        A344794_k = k;
    }
    return (seq_t)A344794_first[n];
}
