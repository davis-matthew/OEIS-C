/*
 * A366895  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A366894(i) = A366894(j) for all i, j >= 0.
 * https://oeis.org/A366895
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(n) = restricted growth sequence transform of A366894, where
 *            A366894(n) = A336699(A163511(n)); computed by first-occurrence
 *            ranking of A366894(0..n) with a hash table
 * Range:     u8 n <= 32, u16 n <= 260, u32 n <= 8214, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65538 terms through n = 65537 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static unsigned A366895_primes[64];
static bool A366895_pinit = false;

static seq_t A366895_odd(seq_t x)
{
    if (x == 0) return x;
    while ((x & 1) == 0) x >>= 1;
    return x;
}

static void A366895_init_primes(void)
{
    int np = 0;
    for (unsigned c = 2; np < 64; c++) {
        bool ok = true;
        for (int j = 0; j < np; j++) {
            if (A366895_primes[j] * A366895_primes[j] > c) break;
            if (c % A366895_primes[j] == 0) { ok = false; break; }
        }
        if (ok) A366895_primes[np++] = c;
    }
    A366895_pinit = true;
}

static seq_t A366895_base(idx_t n)
{
    unsigned exps[64];
    int i, cnt = 0;
    for (i = 0; i < 64; i++) exps[i] = 0;
    unsigned prev = 0, bitpos = 1;
    idx_t tmp = n;
    while (tmp) {
        if (tmp & 1) {
            exps[cnt] = bitpos - prev - 1;
            prev = bitpos;
            cnt++;
        }
        bitpos++;
        tmp >>= 1;
    }
    if (cnt > 0) exps[cnt - 1]++;

    seq_t sig = 1;
    for (i = 1; i < cnt; i++) {
        if (exps[i] == 0) continue;
        seq_t p = (seq_t)A366895_primes[i];
        seq_t pw = 1, s = 1;
        for (unsigned k = 0; k < exps[i]; k++) {
            pw *= p;
            s += pw;
        }
        sig *= s;
    }
    seq_t o = A366895_odd(sig);
    return A366895_odd(o + 1);
}

static uint32_t *A366895_rg = 0;
static size_t A366895_done = 0;

#define A366895_NB 65521

seq_t a(idx_t n)
{
    if (!A366895_pinit) A366895_init_primes();
    if ((size_t)n >= A366895_done) {
        size_t need = (size_t)n + 1;
        if (need < A366895_done * 2) need = A366895_done * 2;
        if (need < 1024) need = 1024;
        free(A366895_rg);
        A366895_rg = (uint32_t *)malloc(need * sizeof(uint32_t));
        seq_t *keys = mem_new(seq_t, need);
        int *next = (int *)malloc(need * sizeof(int));
        int *head = (int *)malloc(A366895_NB * sizeof(int));
        for (int b = 0; b < A366895_NB; b++) head[b] = -1;
        size_t nk = 0;
        for (size_t k = 0; k < need; k++) {
            seq_t key = A366895_base((idx_t)k);
            int b = (int)(long long)(key % (seq_t)A366895_NB);
            int j = head[b];
            while (j >= 0 && !(keys[j] == key)) j = next[j];
            if (j < 0) {
                keys[nk] = key;
                next[nk] = head[b];
                head[b] = (int)nk;
                j = (int)nk;
                nk++;
            }
            A366895_rg[k] = (uint32_t)(j + 1);
        }
        mem_free(keys);
        free(next);
        free(head);
        A366895_done = need;
    }
    return (seq_t)A366895_rg[n];
}
