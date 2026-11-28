/*
 * A186781  Integer solutions x to the equation A064380(x)-A000010(x)=5.
 * https://oeis.org/A186781
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th x (increasing) with A064380(x) - A000010(x) = 5;
 *            search over x, where A064380(x) = #{1<=k<x : (v_p(k) & v_p(x))
 *            == 0 for all p|x}, counted by enumerating the prime-power parts
 *            of k plus inclusion-exclusion for the cofactor coprime to x
 * Range:     u8 n <= 8, u16 n <= 200, u32 n <= 200, u64 n <= 200,
 *            u128 n <= 200, big any n
 * Validated: full, pass, 200 terms through n = 200 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>

static idx_t sd_p[16];
static idx_t sd_e[16];
static size_t sd_pc;
static idx_t sd_sub[1 << 15];
static int sd_sgn[1 << 15];
static size_t sd_nsub;

static idx_t sd_coprime_count(idx_t M)
{
    idx_t s = 0;
    size_t i;
    long long t = 0;
    for (i = 0; i < sd_nsub; i++) {
        idx_t q = M / sd_sub[i];
        if (sd_sgn[i] > 0) t += (long long)q; else t -= (long long)q;
    }
    s = (idx_t)t;
    return s;
}

static idx_t sd_rec(size_t i, idx_t M)
{
    if (M == 0) return 0;
    if (i == sd_pc) return sd_coprime_count(M);
    idx_t p = sd_p[i], e = sd_e[i];
    idx_t total = 0;
    idx_t pw = 1;
    idx_t v;
    for (v = 0;; v++) {
        if ((v & e) == 0) total += sd_rec(i + 1, M / pw);
        if (pw > M / p) break;
        pw *= p;
    }
    return total;
}

static bool sd_test(idx_t x)
{
    if (x < 2) return false;
    idx_t tmp = x;
    idx_t phi = 1;
    idx_t d;
    sd_pc = 0;
    for (d = 2; d <= tmp / d; d++) {
        if (tmp % d == 0) {
            idx_t e = 0;
            phi *= (d - 1);
            tmp /= d;
            e = 1;
            while (tmp % d == 0) { tmp /= d; phi *= d; e++; }
            sd_p[sd_pc] = d; sd_e[sd_pc] = e; sd_pc++;
        }
    }
    if (tmp > 1) {
        phi *= (tmp - 1);
        sd_p[sd_pc] = tmp; sd_e[sd_pc] = 1; sd_pc++;
    }
    /* subsets of the distinct primes */
    sd_nsub = (size_t)1 << sd_pc;
    {
        size_t m, j;
        for (m = 0; m < sd_nsub; m++) {
            idx_t pr = 1;
            int sg = 1;
            for (j = 0; j < sd_pc; j++)
                if (m & ((size_t)1 << j)) { pr *= sd_p[j]; sg = -sg; }
            sd_sub[m] = pr;
            sd_sgn[m] = sg;
        }
    }
    idx_t cnt = sd_rec(0, x - 1);
    return cnt == phi + 5;
}

static idx_t *sd_terms = 0;
static size_t sd_nterms = 0, sd_cap = 0;
static idx_t sd_next = 2;

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    while (sd_nterms < (size_t)n) {
        if (sd_test(sd_next)) {
            if (sd_nterms == sd_cap) {
                sd_cap = sd_cap ? sd_cap * 2 : 256;
                sd_terms = (idx_t *)realloc(sd_terms, sd_cap * sizeof(idx_t));
            }
            sd_terms[sd_nterms++] = sd_next;
        }
        sd_next++;
    }
    return (seq_t)sd_terms[n - 1];
}
