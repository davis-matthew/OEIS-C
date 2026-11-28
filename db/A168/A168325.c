/*
 * A168325  Terms of A123239 which are also primes in Z(i).
 * https://oeis.org/A168325
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th prime p in A123239 (p never divides 3^k - 2) with p
 *            == 3 (mod 4), i.e. p is a Gaussian prime; computed by prime
 *            search + BSGS discrete log
 * Range:     u8 n <= 12, u16 n <= 48, u32 n <= 48, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 48 terms through n = 48 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

static uint64_t A168325_modpow(uint64_t base, uint64_t exp, uint64_t mod)
{
    uint64_t result = 1 % mod;
    uint64_t b = base % mod;
    while (exp) {
        if (exp & 1)
            result = (uint64_t)((unsigned __int128)result * b % mod);
        b = (uint64_t)((unsigned __int128)b * b % mod);
        exp >>= 1;
    }
    return result;
}

struct A168325_pair {
    uint64_t v;
    uint64_t j;
};

static int A168325_cmp(const void *p1, const void *p2)
{
    const struct A168325_pair *x = (const struct A168325_pair *)p1;
    const struct A168325_pair *y = (const struct A168325_pair *)p2;
    if (x->v < y->v) return -1;
    if (x->v > y->v) return 1;
    return 0;
}

/* true if some k has 3^k == 2 (mod p), p odd prime > 3 */
static bool A168325_has_k(uint64_t p)
{
    static struct A168325_pair tbl[4096];
    uint64_t m = 0;
    while ((m + 1) * (m + 1) <= p - 1)
        ++m;
    ++m;
    if (m > 4096) m = 4096; /* not reached in practical range */
    uint64_t val = 1;
    tbl[0].v = 1;
    tbl[0].j = 0;
    for (uint64_t j = 1; j < m; ++j) {
        val = (uint64_t)((unsigned __int128)val * 3 % p);
        tbl[j].v = val;
        tbl[j].j = j;
    }
    qsort(tbl, (size_t)m, sizeof(struct A168325_pair), A168325_cmp);

    uint64_t factor = A168325_modpow(3, (p - 1) - m, p);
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
        cur = (uint64_t)((unsigned __int128)cur * factor % p);
    }
    return false;
}

static uint64_t *A168325_primes = NULL;
static size_t A168325_plen = 0, A168325_pcap = 0;
static uint64_t A168325_next = 3;

static bool A168325_isprime(uint64_t n)
{
    for (size_t i = 0; i < A168325_plen; ++i) {
        uint64_t q = A168325_primes[i];
        if (q * q > n)
            break;
        if (n % q == 0)
            return false;
    }
    return true;
}

static uint64_t A168325_next_prime(void)
{
    while (1) {
        uint64_t c = A168325_next;
        A168325_next += 2;
        if (A168325_isprime(c)) {
            if (A168325_plen == A168325_pcap) {
                size_t nc = A168325_pcap ? A168325_pcap * 2 : 64;
                uint64_t *t = (uint64_t *)realloc(A168325_primes, nc * sizeof(uint64_t));
                if (!t) exit(1);
                A168325_primes = t;
                A168325_pcap = nc;
            }
            A168325_primes[A168325_plen++] = c;
            return c;
        }
    }
}

static seq_t *A168325_cache = NULL;
static size_t A168325_len = 0, A168325_cap = 0;

seq_t a(idx_t n)
{
    if (n == 0)
        return 0;
    /* seed prime list with 3 (odd candidates start at 3, so 3 is found by loop) */
    while (A168325_len < (size_t)n) {
        uint64_t p = A168325_next_prime();
        if (p % 4 != 3)
            continue;
        bool inseq = (p == 3) ? true : !A168325_has_k(p);
        if (inseq) {
            if (A168325_len == A168325_cap) {
                size_t nc = A168325_cap ? A168325_cap * 2 : 16;
                seq_t *t = mem_resize(seq_t, A168325_cache, nc);
                if (!t) exit(1);
                A168325_cache = t;
                A168325_cap = nc;
            }
            A168325_cache[A168325_len++] = (seq_t)p;
        }
    }
    return A168325_cache[n - 1];
}
