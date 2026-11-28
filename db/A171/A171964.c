/*
 * A171964  "Late bird" numbers in A100208.
 * https://oeis.org/A171964
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th value v (in order of appearance) of A100208 with
 *            A100208(m)=v at position m > v; found by generating A100208
 *            (a(1)=1, a(k)=least unused m with m^2+a(k-1)^2 prime)
 * Range:     u8 n <= 2, u16 n <= 78, u32 n <= 144, u64 n <= 144,
 *            u128 n <= 144, big any n
 * Validated: partial, pass, 144 terms through n = 144 (2026-11-21)
 * Helpers:   is_prime_seq, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "../utils/is_prime_seq.h"
#include "../utils/mem.h"

static unsigned char *L_seen = NULL;
static idx_t L_cap = 0;
static idx_t L_pos = 0;      /* positions generated so far */
static idx_t L_prev = 0;     /* last value */
static idx_t L_lo = 1;       /* smallest possibly-unused value */
static seq_t *L_birds = NULL;
static idx_t L_nb = 0, L_bcap = 0;

static void L_ensure(idx_t v)
{
    if (v < L_cap) return;
    idx_t nc = L_cap ? L_cap : 1024;
    while (nc <= v) nc *= 2;
    unsigned char *t = (unsigned char *)realloc(L_seen, (size_t)nc);
    if (!t) exit(EXIT_FAILURE);
    memset(t + L_cap, 0, (size_t)(nc - L_cap));
    L_seen = t;
    L_cap = nc;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (L_pos == 0) {
        L_ensure(1);
        L_seen[1] = 1;
        L_pos = 1;
        L_prev = 1;
    }
    while (L_nb < n) {
        idx_t v = L_lo;
        for (;;) {
            L_ensure(v);
            if (L_seen[v]) {
                if (v == L_lo) L_lo++;
                v++;
                continue;
            }
            seq_t vv = (seq_t)v, pp = (seq_t)L_prev;
            if (is_prime_seq(vv * vv + pp * pp)) break;
            v++;
        }
        L_seen[v] = 1;
        L_pos++;
        L_prev = v;
        if (L_pos > v) {
            if (L_nb >= L_bcap) {
                idx_t nc = L_bcap ? L_bcap * 2 : 64;
                seq_t *t = mem_resize(seq_t, L_birds, (size_t)nc);
                if (!t) exit(EXIT_FAILURE);
                L_birds = t;
                L_bcap = nc;
            }
            L_birds[L_nb++] = (seq_t)v;
        }
    }
    return L_birds[n - 1];
}
