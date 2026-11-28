/*
 * A166715  Irregular triangle read by rows: row n lists nonzero quadratic
 *          residues modulo the n-th term of A123239.
 * https://oeis.org/A166715
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   a(n) = n-th nonzero quadratic residue (ascending) in the
 *            concatenated rows; row k = {x^2 mod p : 1<=x<p}, p = A123239(k),
 *            computed by search/sieve
 * Range:     u8 n <= 1353, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "../utils/mem.h"

static uint64_t A166715_modpow(uint64_t base, uint64_t exp, uint64_t mod)
{
    uint64_t result = 1 % mod;
    uint64_t b = base % mod;
    while (exp) {
        if (exp & 1)
            result = (unsigned __int128)result * b % mod;
        b = (unsigned __int128)b * b % mod;
        exp >>= 1;
    }
    return result;
}

struct A166715_pair {
    uint64_t v;
    uint64_t j;
};

static int A166715_cmp(const void *p1, const void *p2)
{
    const struct A166715_pair *a = (const struct A166715_pair *)p1;
    const struct A166715_pair *b = (const struct A166715_pair *)p2;
    if (a->v < b->v) return -1;
    if (a->v > b->v) return 1;
    return 0;
}

static bool A166715_has_k(uint64_t p)
{
    if (p == 2 || p == 3)
        return false;
    uint64_t m = 0;
    while ((m + 1) * (m + 1) <= p - 1)
        ++m;
    ++m;
    static struct A166715_pair tbl[1024];
    uint64_t val = 1;
    tbl[0].v = 1;
    tbl[0].j = 0;
    for (uint64_t j = 1; j < m; ++j) {
        val = (unsigned __int128)val * 3 % p;
        tbl[j].v = val;
        tbl[j].j = j;
    }
    qsort(tbl, (size_t)m, sizeof(struct A166715_pair), A166715_cmp);
    uint64_t factor = A166715_modpow(3, (p - 1) - m, p);
    uint64_t cur = 2 % p;
    for (uint64_t i = 0; i < m; ++i) {
        int64_t lo = 0, hi = (int64_t)m - 1;
        while (lo <= hi) {
            int64_t mid = (lo + hi) >> 1;
            if (tbl[mid].v == cur)
                return true;
            if (tbl[mid].v < cur)
                lo = mid + 1;
            else
                hi = mid - 1;
        }
        cur = (unsigned __int128)cur * factor % p;
    }
    return false;
}

static uint64_t *A166715_primes = NULL;
static size_t A166715_plen = 0, A166715_pcap = 0;
static uint64_t A166715_next = 5;

static void A166715_add_prime(uint64_t p)
{
    if (A166715_plen == A166715_pcap) {
        size_t nc = A166715_pcap ? A166715_pcap * 2 : 16;
        uint64_t *tmp = (uint64_t *)realloc(A166715_primes, nc * sizeof(uint64_t));
        if (!tmp) exit(1);
        A166715_primes = tmp;
        A166715_pcap = nc;
    }
    A166715_primes[A166715_plen++] = p;
}

static bool A166715_isprime_trial(uint64_t n)
{
    for (size_t i = 0; i < A166715_plen; ++i) {
        uint64_t q = A166715_primes[i];
        if (q * q > n) break;
        if (n % q == 0) return false;
    }
    return true;
}

static uint64_t A166715_next_prime(void)
{
    if (A166715_plen == 0) { A166715_add_prime(2); return 2; }
    if (A166715_plen == 1) { A166715_add_prime(3); return 3; }
    while (true) {
        uint64_t c = A166715_next;
        A166715_next += 2;
        if (A166715_isprime_trial(c)) {
            A166715_add_prime(c);
            return c;
        }
    }
}

/* list of A123239 primes (as uint64) */
static uint64_t *A166715_seqp = NULL;
static size_t A166715_slen = 0, A166715_scap = 0;

static uint64_t A166715_term(size_t k) /* k >= 1 */
{
    while (A166715_slen < k) {
        uint64_t p = A166715_next_prime();
        if (!A166715_has_k(p)) {
            if (A166715_slen == A166715_scap) {
                size_t nc = A166715_scap ? A166715_scap * 2 : 16;
                uint64_t *tmp = (uint64_t *)realloc(A166715_seqp, nc * sizeof(uint64_t));
                if (!tmp) exit(1);
                A166715_seqp = tmp;
                A166715_scap = nc;
            }
            A166715_seqp[A166715_slen++] = p;
        }
    }
    return A166715_seqp[k - 1];
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    uint64_t rem = (uint64_t)n;
    for (size_t k = 1;; ++k) {
        uint64_t p = A166715_term(k);
        uint64_t len = (p == 2) ? 1 : (p - 1) / 2;
        if (rem > len) {
            rem -= len;
            continue;
        }
        if (p == 2) return (seq_t)1;
        unsigned char *mark = (unsigned char *)calloc((size_t)p, 1);
        if (!mark) exit(1);
        for (uint64_t x = 1; x <= (p - 1) / 2; ++x)
            mark[(size_t)((x * x) % p)] = 1;
        uint64_t cnt = 0, ans = 1;
        for (uint64_t x = 1; x < p; ++x) {
            if (mark[x]) {
                if (++cnt == rem) { ans = x; break; }
            }
        }
        free(mark);
        return (seq_t)ans;
    }
}
