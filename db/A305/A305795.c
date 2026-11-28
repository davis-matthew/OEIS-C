/*
 * A305795  Restricted growth sequence transform of A305794, a filter sequence
 *          constructed from the binary expansions of the divisors of n.
 * https://oeis.org/A305795
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth sequence transform of A305794, where
 *            A305794(n) = Product_{d|n, d>1} prime(A286622(d)-1). Computed by
 *            sieve: the product of primes is equivalent to the multiset of
 *            canonical binary run-length vectors of the divisors d>1, so
 *            classes are grouped by that sorted multiset
 * Range:     u8 n <= 369, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>

static uint64_t *A305795_lab = NULL;
static size_t A305795_cap = 0;
static uint64_t A305795_maxgen = 0;

static uint64_t *A305795_chash = NULL;
static uint64_t **A305795_ckeys = NULL;
static size_t *A305795_clen = NULL;
static size_t A305795_ccnt = 0;
static size_t A305795_ccap = 0;

static uint64_t *A305795_buf = NULL;
static size_t A305795_bcap = 0;

/* canonical representative of the multiset of run lengths of 1s in d */
static uint64_t A305795_canon(uint64_t d)
{
    unsigned tmp[64];
    size_t len = 0;
    uint64_t m = d;
    while (m) {
        while ((m & 1ULL) == 0) m >>= 1;
        unsigned c = 0;
        while (m & 1ULL) { ++c; m >>= 1; }
        tmp[len++] = c;
    }
    for (size_t i = 1; i < len; ++i) {
        unsigned v = tmp[i];
        size_t j = i;
        while (j > 0 && tmp[j - 1] > v) { tmp[j] = tmp[j - 1]; --j; }
        tmp[j] = v;
    }
    uint64_t r = 0;
    unsigned pos = 0;
    for (size_t i = 0; i < len; ++i) {
        uint64_t ones = (tmp[i] >= 64) ? ~0ULL : ((1ULL << tmp[i]) - 1ULL);
        if (pos < 64) r |= ones << pos;
        pos += tmp[i] + 1;
    }
    return r;
}

static int A305795_cmp(const void *x, const void *y)
{
    uint64_t a = *(const uint64_t *)x, b = *(const uint64_t *)y;
    return (a > b) - (a < b);
}

static void A305795_push(uint64_t v, size_t *cnt)
{
    if (*cnt >= A305795_bcap) {
        A305795_bcap = A305795_bcap ? A305795_bcap * 2 : 64;
        A305795_buf = (uint64_t *)realloc(A305795_buf, A305795_bcap * sizeof(uint64_t));
        if (!A305795_buf) abort();
    }
    A305795_buf[(*cnt)++] = v;
}

static void A305795_generate(uint64_t n)
{
    if (n >= A305795_cap) {
        size_t nc = A305795_cap ? A305795_cap : 64;
        while (nc <= n) nc <<= 1;
        A305795_lab = (uint64_t *)realloc(A305795_lab, nc * sizeof(uint64_t));
        if (!A305795_lab) abort();
        A305795_cap = nc;
    }
    for (uint64_t i = A305795_maxgen + 1; i <= n; ++i) {
        size_t cnt = 0;
        for (uint64_t d = 1; d * d <= i; ++d) {
            if (i % d) continue;
            uint64_t e = i / d;
            if (d > 1) A305795_push(A305795_canon(d), &cnt);
            if (e != d && e > 1) A305795_push(A305795_canon(e), &cnt);
        }
        qsort(A305795_buf, cnt, sizeof(uint64_t), A305795_cmp);
        uint64_t h = 1469598103934665603ULL ^ (uint64_t)cnt;
        for (size_t k = 0; k < cnt; ++k) {
            h ^= A305795_buf[k] + 0x9e3779b97f4a7c15ULL + (h << 6) + (h >> 2);
            h *= 1099511628211ULL;
        }
        size_t found = (size_t)-1;
        for (size_t c = 0; c < A305795_ccnt; ++c) {
            if (A305795_chash[c] != h || A305795_clen[c] != cnt) continue;
            if (cnt == 0 || memcmp(A305795_ckeys[c], A305795_buf, cnt * sizeof(uint64_t)) == 0) {
                found = c;
                break;
            }
        }
        if (found == (size_t)-1) {
            if (A305795_ccnt >= A305795_ccap) {
                A305795_ccap = A305795_ccap ? A305795_ccap * 2 : 64;
                A305795_chash = (uint64_t *)realloc(A305795_chash, A305795_ccap * sizeof(uint64_t));
                A305795_ckeys = (uint64_t **)realloc(A305795_ckeys, A305795_ccap * sizeof(uint64_t *));
                A305795_clen = (size_t *)realloc(A305795_clen, A305795_ccap * sizeof(size_t));
                if (!A305795_chash || !A305795_ckeys || !A305795_clen) abort();
            }
            uint64_t *k = (uint64_t *)malloc((cnt ? cnt : 1) * sizeof(uint64_t));
            if (!k) abort();
            if (cnt) memcpy(k, A305795_buf, cnt * sizeof(uint64_t));
            A305795_chash[A305795_ccnt] = h;
            A305795_ckeys[A305795_ccnt] = k;
            A305795_clen[A305795_ccnt] = cnt;
            found = A305795_ccnt++;
        }
        A305795_lab[i] = (uint64_t)found + 1;
    }
    A305795_maxgen = n;
}

seq_t a(idx_t n)
{
    uint64_t nn = (uint64_t)n;
    if (nn > A305795_maxgen) A305795_generate(nn);
    return (seq_t)A305795_lab[nn];
}
