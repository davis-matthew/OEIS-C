/*
 * A355830  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A046523(i) = A046523(j) and A345000(i) = A345000(j) for all i,
 *          j >= 1.
 * https://oeis.org/A355830
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth sequence transform of the pair
 *            [A046523(n), A345000(n)]; computed by sorting the keys and
 *            labelling classes in order of first occurrence
 * Range:     u8 none, u16 n <= 11839, u32 n <= 21887, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   gcd, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/gcd.h"
#include "../utils/mem.h"

static seq_t A345000_deriv_uint(uint64_t n)
{
    if (n <= 1) return 0;
    seq_t res = 0;
    uint64_t tmp = n;
    for (uint64_t p = 2; p * p <= tmp; ++p) {
        if (tmp % p == 0) {
            uint64_t e = 0;
            while (tmp % p == 0) { ++e; tmp /= p; }
            res += (seq_t)e * ((seq_t)n / (seq_t)p);
        }
    }
    if (tmp > 1) res += (seq_t)(n / tmp);
    return res;
}

static seq_t A345000_powmod_seq(seq_t base, idx_t exp, seq_t mod)
{
    if (mod == 0) return 0;
    seq_t res = 1 % mod;
    while (exp) {
        if (exp & 1) res = (res * base) % mod;
        base = (base * base) % mod;
        exp >>= 1;
    }
    return res;
}

#define A345000_MAX_PRIMES 64
static uint64_t A345000_rep_primes[A345000_MAX_PRIMES];
static size_t A345000_rep_prime_cnt = 0;

static void A345000_add_next_prime(void)
{
    uint64_t candidate = A345000_rep_prime_cnt == 0 ? 2 : A345000_rep_primes[A345000_rep_prime_cnt-1] + 1;
    while (1) {
        bool prime = true;
        for (size_t j = 0; j < A345000_rep_prime_cnt; ++j) {
            if (candidate % A345000_rep_primes[j] == 0) { prime = false; break; }
        }
        if (prime) break;
        ++candidate;
    }
    if (A345000_rep_prime_cnt < A345000_MAX_PRIMES) A345000_rep_primes[A345000_rep_prime_cnt++] = candidate;
}

static void A345000_ensure_rep_primes(size_t needed)
{
    while (A345000_rep_prime_cnt < needed && A345000_rep_prime_cnt < A345000_MAX_PRIMES) A345000_add_next_prime();
}

static seq_t A345000_a(idx_t n)
{
    uint64_t nn = n;

    if (nn == 0) return 0;
    if (nn == 1) return 1;

    seq_t Dn = A345000_deriv_uint(nn);

    A345000_ensure_rep_primes(1);
    seq_t primorials[A345000_MAX_PRIMES+1];
    size_t k = 0;
    unsigned __int128 prod = 1;
    primorials[0] = 1;
    while (1) {
        A345000_ensure_rep_primes(k+1);
        uint64_t prime = A345000_rep_primes[k];
        unsigned __int128 next = prod * prime;
        if (next > nn) break;
        prod = next;
        primorials[++k] = (seq_t)prod;
    }
    size_t len = k + 1;

    uint64_t m = nn;
    unsigned digits[A345000_MAX_PRIMES+1] = {0};
    for (int i = (int)k; i >= 0; --i) {
        unsigned d = (unsigned)(m / (uint64_t)primorials[i]);
        digits[i] = d;
        m -= (uint64_t)d * (uint64_t)primorials[i];
    }

    seq_t pow_i[A345000_MAX_PRIMES+1];
    for (size_t i = 0; i < len; ++i) {
        pow_i[i] = A345000_powmod_seq((seq_t)A345000_rep_primes[i], digits[i], Dn);
    }

    seq_t prefix[A345000_MAX_PRIMES+1], suffix[A345000_MAX_PRIMES+1];
    if (len > 0) {
        prefix[0] = pow_i[0] % Dn;
        for (size_t i = 1; i < len; ++i)
            prefix[i] = (prefix[i-1] * pow_i[i]) % Dn;

        suffix[len-1] = pow_i[len-1] % Dn;
        for (int i = (int)len-2; i >= 0; --i)
            suffix[i] = (suffix[i+1] * pow_i[i]) % Dn;
    }

    seq_t D2Mod = 0;
    for (size_t i = 0; i < len; ++i) {
        unsigned e = digits[i];
        if (e == 0) continue;

        seq_t prod_except;
        if (i == 0)            prod_except = suffix[1];
        else if (i == len-1)   prod_except = prefix[len-2];
        else                   prod_except = (prefix[i-1] * suffix[i+1]) % Dn;

        seq_t p_ex1 = A345000_powmod_seq((seq_t)A345000_rep_primes[i], e-1, Dn);

        seq_t term = ((seq_t)e * ((prod_except * p_ex1) % Dn)) % Dn;
        D2Mod += term;
        D2Mod %= Dn;
    }

    return gcd(Dn, D2Mod);
}

/* A046523(m): smallest number with the same prime signature as m */
static seq_t A046523_a(uint64_t m)
{
    static const unsigned sp[16] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53};
    unsigned ex[24];
    int c = 0;
    uint64_t t = m;
    for (uint64_t p = 2; p * p <= t; ++p) {
        if (t % p == 0) {
            unsigned e = 0;
            while (t % p == 0) { ++e; t /= p; }
            ex[c++] = e;
        }
    }
    if (t > 1) ex[c++] = 1;
    for (int i = 1; i < c; ++i) {
        unsigned v = ex[i];
        int j = i - 1;
        while (j >= 0 && ex[j] < v) { ex[j+1] = ex[j]; --j; }
        ex[j+1] = v;
    }
    seq_t r = 1;
    for (int i = 0; i < c && i < 16; ++i)
        for (unsigned e = 0; e < ex[i]; ++e) r *= (seq_t)sp[i];
    return r;
}

static seq_t *A355830_k1 = NULL;
static seq_t *A355830_k2 = NULL;

static int A355830_cmp(const void *pa, const void *pb)
{
    size_t x = *(const size_t *)pa, y = *(const size_t *)pb;
    if (A355830_k1[x] < A355830_k1[y]) return -1;
    if (A355830_k1[y] < A355830_k1[x]) return 1;
    if (A355830_k2[x] < A355830_k2[y]) return -1;
    if (A355830_k2[y] < A355830_k2[x]) return 1;
    if (x < y) return -1;
    if (x > y) return 1;
    return 0;
}

static seq_t *A355830_lab = NULL;
static size_t A355830_cap = 0;

static void A355830_build(size_t N)
{
    size_t i;
    A355830_k1 = mem_new(seq_t, N + 1);
    A355830_k2 = mem_new(seq_t, N + 1);
    size_t *ord = (size_t *)malloc(N * sizeof(size_t));
    size_t *rep = (size_t *)malloc((N + 1) * sizeof(size_t));
    seq_t *lab = mem_new(seq_t, N + 1);
    for (i = 1; i <= N; ++i) {
        A355830_k1[i] = A046523_a((uint64_t)i);
        A355830_k2[i] = A345000_a((idx_t)i);
        ord[i - 1] = i;
    }
    qsort(ord, N, sizeof(size_t), A355830_cmp);
    size_t first = ord[0];
    rep[first] = first;
    for (i = 1; i < N; ++i) {
        size_t x = ord[i], y = ord[i - 1];
        bool same = !(A355830_k1[x] < A355830_k1[y]) && !(A355830_k1[y] < A355830_k1[x])
                 && !(A355830_k2[x] < A355830_k2[y]) && !(A355830_k2[y] < A355830_k2[x]);
        if (same) rep[x] = first;
        else { first = x; rep[x] = x; }
    }
    seq_t c = 0;
    for (i = 1; i <= N; ++i) {
        if (rep[i] == i) { ++c; lab[i] = c; }
        else lab[i] = lab[rep[i]];
    }
    free(ord);
    free(rep);
    mem_free(A355830_k1);
    mem_free(A355830_k2);
    A355830_k1 = NULL;
    A355830_k2 = NULL;
    if (A355830_lab) mem_free(A355830_lab);
    A355830_lab = lab;
    A355830_cap = N;
}

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    if (N > A355830_cap) {
        size_t want = A355830_cap * 2;
        if (want < N) want = N;
        if (want < 1024) want = 1024;
        A355830_build(want);
    }
    return A355830_lab[N];
}
