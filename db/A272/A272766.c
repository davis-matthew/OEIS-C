/*
 * A272766  Numbers n such that A281363(n) = n-1.
 * https://oeis.org/A272766
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   search: n is a term iff A281363(n) = n-1, where A281363(n) =
 *            ord_{(2n)^2-1}(2) / gcd(ord_{(2n)^2-1}(2), 2n)
 * Range:     u8 n <= 36, u16 n <= 60, u32 n <= 60, u64 n <= 60, u128 n <= 60,
 *            big any n
 * Validated: partial, pass, 60 terms through n = 60 (2026-11-21)
 * Helpers:   powmod_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/powmod_u64.h"

static void A272766_factor(uint64_t x, uint64_t *pr, int *pe, int *cnt)
{
    uint64_t d;
    *cnt = 0;
    if (x % 2 == 0) {
        int e = 0;
        while (x % 2 == 0) { x /= 2; e++; }
        pr[*cnt] = 2; pe[*cnt] = e; (*cnt)++;
    }
    for (d = 3; d * d <= x; d += 2) {
        if (x % d == 0) {
            int e = 0;
            while (x % d == 0) { x /= d; e++; }
            pr[*cnt] = d; pe[*cnt] = e; (*cnt)++;
        }
    }
    if (x > 1) { pr[*cnt] = x; pe[*cnt] = 1; (*cnt)++; }
}

/* add prime factors of phi(x) (with multiplicity) to list, return phi(x) */
static uint64_t A272766_phi_factors(uint64_t x, uint64_t *list, int *n)
{
    uint64_t pr[64], phi = 1;
    int pe[64], cnt, i, j;
    A272766_factor(x, pr, pe, &cnt);
    for (i = 0; i < cnt; i++) {
        uint64_t sp[64];
        int se[64], sc;
        for (j = 1; j < pe[i]; j++) {
            list[(*n)++] = pr[i];
            phi *= pr[i];
        }
        phi *= pr[i] - 1;
        if (pr[i] > 2) {
            A272766_factor(pr[i] - 1, sp, se, &sc);
            for (j = 0; j < sc; j++) {
                int e;
                for (e = 0; e < se[j]; e++)
                    list[(*n)++] = sp[j];
            }
        }
    }
    return phi;
}

static uint64_t A272766_A281363(uint64_t k)
{
    uint64_t list[512];
    int n = 0, i;
    uint64_t D = 4 * k * k - 1;
    uint64_t t, a, b, pa, pb, x, y;
    a = 2 * k - 1;
    b = 2 * k + 1;
    pa = A272766_phi_factors(a, list, &n);
    pb = A272766_phi_factors(b, list, &n);
    t = pa * pb;
    for (i = 0; i < n; i++) {
        uint64_t p = list[i];
        while (t % p == 0) {
            uint64_t cand = t / p;
            if (powmod_u64(2, cand, D) == 1)
                t = cand;
            else
                break;
        }
    }
    x = t;
    y = 2 * k;
    while (y) { uint64_t r = x % y; x = y; y = r; }
    return t / x;
}

static uint64_t *A272766_terms = NULL;
static size_t A272766_cnt = 0, A272766_cap = 0;
static uint64_t A272766_next = 2;

seq_t a(idx_t n)
{
    while (A272766_cnt < (size_t)n) {
        if (A272766_cnt == A272766_cap) {
            size_t nc = A272766_cap ? A272766_cap * 2 : 256;
            uint64_t *np = (uint64_t *)realloc(A272766_terms, nc * sizeof(uint64_t));
            if (!np) break;
            A272766_terms = np;
            A272766_cap = nc;
        }
        while (A272766_A281363(A272766_next) != A272766_next - 1)
            A272766_next++;
        A272766_terms[A272766_cnt++] = A272766_next;
        A272766_next++;
    }
    return (seq_t)A272766_terms[(size_t)n - 1];
}
