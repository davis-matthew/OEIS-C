/*
 * A256499  Primes in the 9th-order Fibonacci numbers A127193.
 * https://oeis.org/A256499
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search: generate A127193 (b(1..9)=1, b(10)=9,
 *            b(k)=2*b(k-1)-b(k-10)), rule out terms with a small factor using
 *            residues kept modulo small primes, then run Miller-Rabin on the
 *            rest; a(n) = n-th prime term
 * Range:     u8 n <= 1, u16 n <= 2, u32 n <= 6, u64 n <= 9, u128 n <= 9,
 *            big any n
 * Validated: full, pass, 20 terms through n = 20 (2026-11-26)
 * Helpers:   is_prime_seq, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"
#include "../utils/is_prime_seq.h"

#define A256499_NSP_LIMIT 100000u

static seq_t A256499_powmod(seq_t base, seq_t e, seq_t m)
{
    seq_t r = (seq_t)1;
    seq_t b = base % m;
    while (e > (seq_t)0) {
        if (e % 2 == (seq_t)1) r = (r * b) % m;
        e /= 2;
        if (e > (seq_t)0) b = (b * b) % m;
    }
    return r;
}

/* Miller-Rabin for arbitrary-precision seq_t (products cannot overflow). */
static bool A256499_mr_big(seq_t m)
{
    static const unsigned bases[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    const int nb = (int)(sizeof(bases) / sizeof(bases[0]));
    if (m < (seq_t)2) return false;
    for (int i = 0; i < nb; ++i) {
        if (m == (seq_t)bases[i]) return true;
        if (m % bases[i] == (seq_t)0) return false;
    }
    seq_t m1 = m - 1;
    seq_t d = m1;
    unsigned s = 0;
    while (d % 2 == (seq_t)0) { d /= 2; ++s; }
    for (int i = 0; i < nb; ++i) {
        seq_t x = A256499_powmod((seq_t)bases[i], d, m);
        if (x == (seq_t)1 || x == m1) continue;
        bool ok = false;
        for (unsigned r = 1; r < s; ++r) {
            x = (x * x) % m;
            if (x == m1) { ok = true; break; }
        }
        if (!ok) return false;
    }
    return true;
}

static bool A256499_seq_is_big(void)
{
    seq_t x = (seq_t)1;
    for (int i = 0; i < 200; ++i) x = (seq_t)(x * 2);
    return x != (seq_t)0;
}

seq_t a(idx_t n)
{
    static seq_t *win = NULL;       /* circular window of last 10 terms */
    static seq_t *found = NULL;     /* primes found so far */
    static idx_t found_cnt = 0;
    static idx_t found_cap = 0;
    static idx_t k = 0;             /* index of last generated term */
    static uint32_t *sp = NULL;     /* small primes */
    static size_t nsp = 0;
    static uint32_t *res = NULL;    /* res[j*10 + (k%10)] = b(k) mod sp[j] */
    static bool big = false;

    if (!win) {
        big = A256499_seq_is_big();
        win = mem_new(seq_t, (size_t)10);
        found_cap = 16;
        found = mem_new(seq_t, (size_t)found_cap);

        unsigned char *comp = (unsigned char *)calloc(A256499_NSP_LIMIT + 1, 1);
        sp = (uint32_t *)malloc(sizeof(uint32_t) * (A256499_NSP_LIMIT + 1));
        for (uint32_t i = 2; i <= A256499_NSP_LIMIT; ++i) {
            if (!comp[i]) {
                sp[nsp++] = i;
                for (uint64_t j = (uint64_t)i * i; j <= A256499_NSP_LIMIT; j += i)
                    comp[j] = 1;
            }
        }
        free(comp);
        res = (uint32_t *)calloc(nsp * 10, sizeof(uint32_t));
    }

    while (found_cnt < n) {
        k++;
        seq_t t;
        if (k <= 9) {
            t = (seq_t)1;
        } else if (k == 10) {
            t = (seq_t)9;
        } else {
            t = (seq_t)(2 * win[(k - 1) % 10] - win[(k - 10) % 10]);
        }
        win[k % 10] = t;

        bool divisible = false;
        unsigned slot = (unsigned)(k % 10);
        unsigned s1 = (unsigned)((k - 1) % 10);
        for (size_t j = 0; j < nsp; ++j) {
            uint32_t p = sp[j];
            uint32_t r;
            if (k <= 9) r = 1 % p;
            else if (k == 10) r = 9 % p;
            else {
                uint32_t r1 = res[j * 10 + s1];
                uint32_t r10 = res[j * 10 + slot]; /* (k-10)%10 == k%10 */
                r = (uint32_t)((2ull * r1 + p - r10) % p);
            }
            res[j * 10 + slot] = r;
            if (r == 0 && !divisible) {
                if (!(t == (seq_t)p)) divisible = true;
            }
        }

        if (divisible) continue;
        if (!(t > (seq_t)1)) continue;
        bool pr = big ? A256499_mr_big(t) : is_prime_seq(t);
        if (pr) {
            if (found_cnt >= found_cap) {
                idx_t nc = found_cap * 2;
                seq_t *nf = mem_new(seq_t, (size_t)nc);
                for (idx_t i = 0; i < found_cnt; ++i) nf[i] = found[i];
                mem_free(found);
                found = nf;
                found_cap = nc;
            }
            found[found_cnt++] = t;
        }
    }
    return found[n - 1];
}
