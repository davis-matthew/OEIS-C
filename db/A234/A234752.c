/*
 * A234752  Binary encodings of reducible polynomials over GF(2)that are fixed
 *          by blue code: a(n) = A091242(A234749(n)).
 * https://oeis.org/A234752
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A091242(A234749(n)): the n-th reducible GF(2) polynomial
 *            (binary-coded) fixed by blue code, i.e. p(x+1)=p(x). Computed by
 *            search: the fixed polynomials are q(x^2+x). The m-th one in
 *            sorted order is the XOR of a reduced echelon basis over the bits
 *            of m. Each is tested for reducibility with...
 * Range:     u8 n <= 11, u16 n <= 232, u32 n <= 232, u64 n <= 232,
 *            u128 n <= 232, big any n
 * Validated: full, pass, 232 terms through n = 232 (2026-11-26)
 * Helpers:   bit_length, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "../utils/bit_length.h"
#include "../utils/mem.h"

static seq_t A234752_pmod(seq_t a, seq_t b)
{
    unsigned db = bit_length(b);
    while (a != 0 && bit_length(a) >= db) {
        unsigned sh = bit_length(a) - db;
        a ^= (b << sh);
    }
    return a;
}

static seq_t A234752_pgcd(seq_t a, seq_t b)
{
    while (b != 0) {
        seq_t t = A234752_pmod(a, b);
        a = b;
        b = t;
    }
    return a;
}

/* a*b mod p over GF(2), deg p = D (p has bit D set), a,b of degree < D */
static seq_t A234752_mulmod(seq_t a, seq_t b, seq_t p, unsigned D)
{
    seq_t res = 0;
    seq_t top = (seq_t)1 << D;
    unsigned nb = bit_length(b);
    for (unsigned i = nb; i-- > 0;) {
        res <<= 1;
        if (res & top)
            res ^= p;
        if ((b >> i) & 1)
            res ^= a;
    }
    return res;
}

static bool A234752_reducible(seq_t p)
{
    if (p < 4)
        return false;
    unsigned D = bit_length(p) - 1;
    if ((p & 1) == 0)
        return true;
    seq_t r = 2;
    for (unsigned d = 1; d <= D / 2; ++d) {
        r = A234752_mulmod(r, r, p, D);
        seq_t g = A234752_pgcd(p, r ^ 2);
        if (g != 1)
            return true;
    }
    return false;
}

static seq_t *A234752_basis = NULL;
static unsigned A234752_nbasis = 0;

static void A234752_extend_basis(unsigned k_needed)
{
    while (A234752_nbasis <= k_needed) {
        unsigned k = A234752_nbasis;
        seq_t *nb = mem_resize(seq_t, A234752_basis, (size_t)k + 1);
        if (!nb)
            exit(1);
        A234752_basis = nb;
        /* y^k with y = x^2 + x */
        seq_t pw = 1;
        for (unsigned i = 0; i < k; ++i)
            pw = (pw << 2) ^ (pw << 1);
        for (unsigned j = 0; j < k; ++j) {
            if ((pw >> (2 * j)) & 1)
                pw ^= A234752_basis[j];
        }
        A234752_basis[k] = pw;
        A234752_nbasis = k + 1;
    }
}

static seq_t A234752_fixed(idx_t m)
{
    seq_t res = 0;
    unsigned k = 0;
    while (m) {
        if (m & 1) {
            A234752_extend_basis(k);
            res ^= A234752_basis[k];
        }
        m >>= 1;
        ++k;
    }
    return res;
}

static seq_t *A234752_cache = NULL;
static size_t A234752_len = 0, A234752_cap = 0;
static idx_t A234752_m = 0;

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)0;
    while (A234752_len < (size_t)n) {
        ++A234752_m;
        seq_t p = A234752_fixed(A234752_m);
        if (A234752_reducible(p)) {
            if (A234752_len == A234752_cap) {
                size_t nc = A234752_cap ? A234752_cap * 2 : 16;
                seq_t *np = mem_resize(seq_t, A234752_cache, nc);
                if (!np)
                    exit(1);
                A234752_cache = np;
                A234752_cap = nc;
            }
            A234752_cache[A234752_len++] = p;
        }
    }
    return A234752_cache[n - 1];
}
