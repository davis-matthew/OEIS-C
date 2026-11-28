/*
 * A369294  Lexicographically earliest sequence of distinct positive integers
 *          such that a(1) = 1, a(2) = 2, a(3) = 3, and for any n > 3,
 *          A091255(a(n), a(n-2)) <> 1 and A091255(a(n), a(n-1)) = 1.
 * https://oeis.org/A369294
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   greedy search -- a(1..3) = 1,2,3; for n > 3, a(n) is the
 *            smallest unused k with gcd_GF2(k, a(n-1)) = 1 and gcd_GF2(k,
 *            a(n-2)) <> 1 (A091255 = gcd of the binary polynomials over
 *            GF(2))
 * Range:     u8 n <= 77, u16 n <= 9850, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

static int A369294_deg(uint64_t p)
{
    return 63 - __builtin_clzll(p);
}

/* SHARED_HELPER: gcd of two binary polynomials over GF(2) (carryless gcd) */
static uint64_t A369294_pgcd(uint64_t x, uint64_t y)
{
    while (y != 0)
    {
        int dy = A369294_deg(y);
        while (x != 0)
        {
            int dx = A369294_deg(x);
            if (dx < dy) break;
            x ^= (y << (dx - dy));
        }
        uint64_t r = x;
        x = y;
        y = r;
    }
    return x;
}

static uint64_t *A369294_seq = NULL;
static size_t A369294_cap = 0;
static size_t A369294_cnt = 0;
static unsigned char *A369294_used = NULL;
static size_t A369294_ucap = 0;
static size_t A369294_low = 1;

static void A369294_push(uint64_t v)
{
    if (A369294_cnt >= A369294_cap)
    {
        size_t nc = A369294_cap ? A369294_cap * 2 : 1024;
        uint64_t *ns = (uint64_t *)realloc(A369294_seq, nc * sizeof(uint64_t));
        if (!ns) abort();
        A369294_seq = ns;
        A369294_cap = nc;
    }
    A369294_seq[A369294_cnt++] = v;
}

static void A369294_mark(size_t k)
{
    if (k >= A369294_ucap)
    {
        size_t nc = A369294_ucap ? A369294_ucap : 4096;
        while (nc <= k) nc *= 2;
        unsigned char *nu = (unsigned char *)realloc(A369294_used, nc);
        if (!nu) abort();
        memset(nu + A369294_ucap, 0, nc - A369294_ucap);
        A369294_used = nu;
        A369294_ucap = nc;
    }
    A369294_used[k] = 1;
}

seq_t a(idx_t n)
{
    if (A369294_cnt == 0)
    {
        size_t i;
        for (i = 1; i <= 3; i++)
        {
            A369294_push((uint64_t)i);
            A369294_mark(i);
        }
        A369294_low = 4;
    }
    while (A369294_cnt < (size_t)n)
    {
        uint64_t p1 = A369294_seq[A369294_cnt - 1];
        uint64_t p2 = A369294_seq[A369294_cnt - 2];
        while (A369294_low < A369294_ucap && A369294_used[A369294_low]) A369294_low++;
        size_t k;
        for (k = A369294_low;; k++)
        {
            if (k < A369294_ucap && A369294_used[k]) continue;
            uint64_t kv = (uint64_t)k;
            if (A369294_pgcd(kv, p2) != 1 && A369294_pgcd(kv, p1) == 1)
                break;
        }
        A369294_push((uint64_t)k);
        A369294_mark(k);
    }
    return (seq_t)A369294_seq[n - 1];
}
