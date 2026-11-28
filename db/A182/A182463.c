/*
 * A182463  Integers m arising from A068977.
 * https://oeis.org/A182463
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = A324503(A068977(n)); search over k with S(k)=Sum_{d|k}
 *            d/tau(d) an integer, a(n)=S(k) for the n-th such k
 * Range:     u8 n <= 85, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

typedef unsigned __int128 A182463_u128;

static A182463_u128 A182463_gcd(A182463_u128 a, A182463_u128 b)
{
    while (b) { A182463_u128 t = a % b; a = b; b = t; }
    return a;
}

static seq_t *A182463_terms = NULL;
static size_t A182463_cnt = 0, A182463_cap = 0;
static uint64_t A182463_last = 0, A182463_lim = 0;
static uint32_t *A182463_spf = NULL;

static void A182463_push(seq_t v)
{
    if (A182463_cnt == A182463_cap) {
        size_t nc = A182463_cap ? A182463_cap * 2 : 64;
        A182463_terms = mem_resize(seq_t, A182463_terms, nc);
        A182463_cap = nc;
    }
    A182463_terms[A182463_cnt++] = v;
}

static void A182463_extend(void)
{
    uint64_t nl = A182463_lim ? A182463_lim * 2 : 65536;
    free(A182463_spf);
    A182463_spf = (uint32_t *)calloc((size_t)nl + 1, sizeof(uint32_t));
    if (!A182463_spf) exit(1);
    for (uint64_t i = 2; i <= nl; ++i) {
        if (A182463_spf[i] == 0) {
            for (uint64_t j = i; j <= nl; j += i)
                if (A182463_spf[j] == 0) A182463_spf[j] = (uint32_t)i;
        }
    }
    A182463_lim = nl;
    for (uint64_t k = A182463_last + 1; k <= nl; ++k) {
        A182463_u128 pn = 1, pd = 1;
        uint64_t t = k;
        while (t > 1) {
            uint32_t p = A182463_spf[t];
            unsigned e = 0;
            while (t % p == 0) { t /= p; ++e; }
            A182463_u128 num = 0, den = 1, pw = 1;
            for (unsigned i = 0; i <= e; ++i) {
                A182463_u128 td = (A182463_u128)(i + 1);
                A182463_u128 nn = num * td + den * pw;
                A182463_u128 nd = den * td;
                A182463_u128 g = A182463_gcd(nn, nd);
                num = nn / g; den = nd / g;
                pw *= p;
            }
            A182463_u128 nn = pn * num, nd = pd * den;
            A182463_u128 g = A182463_gcd(nn, nd);
            pn = nn / g; pd = nd / g;
        }
        if (pd == 1) A182463_push((seq_t)pn);
    }
    A182463_last = nl;
}

seq_t a(idx_t n)
{
    while (A182463_cnt < (size_t)n) A182463_extend();
    return A182463_terms[(size_t)n - 1];
}
