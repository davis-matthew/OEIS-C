/*
 * A351085  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A327858(i) = A327858(j) and A345000(i) = A345000(j) for all i,
 *          j >= 0.
 * https://oeis.org/A351085
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy, look
 * Formula:   a(n) = restricted growth sequence transform of the ordered pair
 *            [A327858(n), A345000(n)], where A327858(n) = gcd(A003415(n),
 *            A276086(n)) and A345000(n) = gcd(A003415(n),
 *            A003415(A276086(n))). Computed by scanning n = 0..N and giving
 *            each new pair the next unused label
 * Range:     u8 n <= 127, u16 n <= 8191, u32 n <= 18431, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65538 terms through n = 65537 (2026-11-26)
 * Helpers:   gcd, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/gcd.h"
#include "../utils/mem.h"

/* ---------------- A327858 ---------------- */
static uint64_t A327858_nextprime(uint64_t p)
{
    uint64_t c = p + 1;
    for (;; ++c) {
        bool ok = true;
        for (uint64_t d = 2; d * d <= c; ++d) {
            if (c % d == 0) { ok = false; break; }
        }
        if (ok && c >= 2) return c;
    }
}

static seq_t A327858_gcd(seq_t x, seq_t y)
{
    while (y != 0) {
        seq_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

static seq_t A327858_a(idx_t n)
{
    /* A003415(n): arithmetic derivative */
    seq_t der = 0;
    if (n > 1) {
        idx_t rem = n;
        for (idx_t p = 2; p * p <= rem; ++p) {
            int e = 0;
            while (rem % p == 0) { rem /= p; ++e; }
            if (e > 0) der += (seq_t)(n / p) * (seq_t)e;
        }
        if (rem > 1) der += (seq_t)(n / rem);
    }

    /* A276086(n), reduced modulo der when der > 0 (gcd(der, x) = gcd(der, x mod der)) */
    seq_t ex = 1;
    {
        idx_t rem = n;
        uint64_t p = 2;
        while (rem > 0) {
            idx_t d = rem % p;
            rem /= p;
            for (idx_t i = 0; i < d; ++i) {
                if (der != 0) ex = (ex * ((seq_t)p % der)) % der;
                else ex *= (seq_t)p;
            }
            p = A327858_nextprime(p);
        }
    }
    return A327858_gcd(der, ex);
}

/* ---------------- A345000 ---------------- */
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
    base %= mod;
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
    uint64_t primorials[A345000_MAX_PRIMES+1];
    size_t k = 0;
    unsigned __int128 prod = 1;
    primorials[0] = 1;
    while (1) {
        A345000_ensure_rep_primes(k+1);
        uint64_t prime = A345000_rep_primes[k];
        unsigned __int128 next = prod * prime;
        if (next > nn) break;
        prod = next;
        primorials[++k] = (uint64_t)prod;
    }
    size_t len = k + 1;

    uint64_t m = nn;
    unsigned digits[A345000_MAX_PRIMES+1];
    for (size_t i = 0; i < A345000_MAX_PRIMES+1; ++i) digits[i] = 0;
    for (int i = (int)k; i >= 0; --i) {
        unsigned d = (unsigned)(m / primorials[i]);
        digits[i] = d;
        m -= (uint64_t)d * primorials[i];
    }

    seq_t pow_i[A345000_MAX_PRIMES+1];
    for (size_t i = 0; i < len; ++i)
        pow_i[i] = A345000_powmod_seq((seq_t)A345000_rep_primes[i], digits[i], Dn);

    seq_t prefix[A345000_MAX_PRIMES+1], suffix[A345000_MAX_PRIMES+1];
    prefix[0] = pow_i[0] % Dn;
    for (size_t i = 1; i < len; ++i)
        prefix[i] = (prefix[i-1] * pow_i[i]) % Dn;
    suffix[len-1] = pow_i[len-1] % Dn;
    for (int i = (int)len-2; i >= 0; --i)
        suffix[i] = (suffix[i+1] * pow_i[i]) % Dn;

    seq_t D2Mod = 0;
    for (size_t i = 0; i < len; ++i) {
        unsigned e = digits[i];
        if (e == 0) continue;
        seq_t prod_except;
        if (len == 1)          prod_except = 1 % Dn;
        else if (i == 0)       prod_except = suffix[1];
        else if (i == len-1)   prod_except = prefix[len-2];
        else                   prod_except = (prefix[i-1] * suffix[i+1]) % Dn;

        seq_t p_ex1 = A345000_powmod_seq((seq_t)A345000_rep_primes[i], e-1, Dn);
        seq_t term = (((seq_t)e % Dn) * ((prod_except * p_ex1) % Dn)) % Dn;
        D2Mod += term;
        D2Mod %= Dn;
    }

    return gcd(Dn, D2Mod);
}

/* ---------------- main ---------------- */
static uint64_t *A351085_ids = NULL;
static size_t A351085_ids_cap = 0;
static size_t A351085_done = 0;
static seq_t *A351085_pa = NULL;
static seq_t *A351085_pb = NULL;
static size_t A351085_pcap = 0;
static size_t A351085_pcnt = 0;

seq_t a(idx_t n)
{
    size_t need = (size_t)n + 1;
    if (need > A351085_ids_cap) {
        size_t nc = A351085_ids_cap ? A351085_ids_cap : 64;
        while (nc < need) nc *= 2;
        uint64_t *np = (uint64_t *)malloc(nc * sizeof(uint64_t));
        if (A351085_ids) {
            for (size_t i = 0; i < A351085_done; ++i) np[i] = A351085_ids[i];
            free(A351085_ids);
        }
        A351085_ids = np;
        A351085_ids_cap = nc;
    }
    while (A351085_done < need) {
        idx_t m = (idx_t)A351085_done;
        seq_t x = A327858_a(m);
        seq_t y = A345000_a(m);
        size_t found = 0;
        for (size_t j = 0; j < A351085_pcnt; ++j) {
            if (A351085_pa[j] == x && A351085_pb[j] == y) { found = j + 1; break; }
        }
        if (!found) {
            if (A351085_pcnt == A351085_pcap) {
                size_t nc = A351085_pcap ? A351085_pcap * 2 : 64;
                if (A351085_pcap == 0) {
                    A351085_pa = mem_new(seq_t, nc);
                    A351085_pb = mem_new(seq_t, nc);
                } else {
                    A351085_pa = mem_resize(seq_t, A351085_pa, nc);
                    A351085_pb = mem_resize(seq_t, A351085_pb, nc);
                }
                A351085_pcap = nc;
            }
            A351085_pa[A351085_pcnt] = x;
            A351085_pb[A351085_pcnt] = y;
            ++A351085_pcnt;
            found = A351085_pcnt;
        }
        A351085_ids[A351085_done++] = (uint64_t)found;
    }
    return (seq_t)A351085_ids[(size_t)n];
}
