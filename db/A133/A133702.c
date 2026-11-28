/*
 * A133702  Inverse Moebius transform of A023136.
 * https://oeis.org/A133702
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{d|n} A023136(d), where A023136(d) = Sum_{k|odd part
 *            of d} phi(k)/ord_4(k)
 * Range:     u8 n <= 256, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

static void
A133702_factorize_odd(idx_t x, idx_t *primes, int *exps, int *cnt)
{
    *cnt = 0;
    if (x <= 1) return;
    for (idx_t p = 3; p * p <= x; p += 2) {
        if (x % p == 0) {
            int e = 0;
            while (x % p == 0) {
                x /= p;
                ++e;
            }
            primes[(*cnt)++] = p;
            exps[(*cnt) - 1] = e;
        }
    }
    if (x > 1) {
        primes[(*cnt)++] = x;
        exps[(*cnt) - 1] = 1;
    }
}

static seq_t
A133702_mod_pow_u64(seq_t base, uint64_t e, seq_t mod)
{
    uint64_t b = (uint64_t)base % (uint64_t)mod;
    uint64_t r = 1;
    uint64_t m = (uint64_t)mod;
    while (e > 0) {
        if (e & 1ULL) {
            r = (uint64_t)((unsigned __int128)r * b % m);
        }
        b = (uint64_t)((unsigned __int128)b * b % m);
        e >>= 1ULL;
    }
    return (seq_t)r;
}

static seq_t
A133702_order_of_4(seq_t d, seq_t phi_d)
{
    if (d == (seq_t)1) return 1;
    seq_t ord = phi_d;

    uint64_t tmp = (uint64_t)ord;
    uint64_t primes[64];
    int pcnt = 0;
    if (tmp % 2 == 0) {
        primes[pcnt++] = 2;
        while (tmp % 2 == 0) tmp /= 2;
    }
    for (uint64_t p = 3; p * p <= tmp; p += 2) {
        if (tmp % p == 0) {
            primes[pcnt++] = p;
            while (tmp % p == 0) tmp /= p;
        }
    }
    if (tmp > 1) primes[pcnt++] = tmp;

    for (int i = 0; i < pcnt; ++i) {
        uint64_t p = primes[i];
        while (ord % p == 0 &&
               A133702_mod_pow_u64((seq_t)4, (uint64_t)(ord / p), d) == (seq_t)1) {
            ord /= p;
        }
    }
    return ord;
}

static void
A133702_gen_divs(int idx, seq_t cur_d, seq_t cur_phi,
                 const idx_t *pf, const int *exps, int pf_cnt, seq_t *sum)
{
    if (idx == pf_cnt) {
        seq_t ord = A133702_order_of_4(cur_d, cur_phi);
        *sum += cur_phi / ord;
        return;
    }

    const idx_t p = pf[idx];
    const int maxE = exps[idx];

    seq_t p_pow[65];
    seq_t phi_con[65];
    p_pow[0] = (seq_t)1;
    phi_con[0] = (seq_t)1;
    for (int e = 1; e <= maxE; ++e) {
        p_pow[e] = p_pow[e - 1] * (seq_t)p;
        if (e == 1)
            phi_con[e] = (seq_t)(p - 1);
        else
            phi_con[e] = p_pow[e - 1] * (seq_t)(p - 1);
    }

    for (int e = 0; e <= maxE; ++e) {
        A133702_gen_divs(idx + 1, cur_d * p_pow[e], cur_phi * phi_con[e],
                         pf, exps, pf_cnt, sum);
    }
}

static seq_t
A023136_a(idx_t n)
{
    idx_t m = n;
    if (m == 0) return 1;
    while ((m & 1ULL) == 0ULL) m >>= 1;

    idx_t pf[64];
    int ex[64];
    int pf_cnt;
    A133702_factorize_odd(m, pf, ex, &pf_cnt);

    seq_t sum = 0;
    A133702_gen_divs(0, (seq_t)1, (seq_t)1, pf, ex, pf_cnt, &sum);
    return sum;
}

seq_t a(idx_t n)
{
    seq_t total = 0;
    for (idx_t i = 1; i * i <= n; ++i) {
        if (n % i == 0) {
            total += A023136_a(i);
            idx_t j = n / i;
            if (j != i) total += A023136_a(j);
        }
    }
    return total;
}
