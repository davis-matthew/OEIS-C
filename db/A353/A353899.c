/*
 * A353899  Indices of records in A353898.
 * https://oeis.org/A353899
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search -- enumerate candidates n = prod p_i^(e_i) with exponents
 *            powers of 2, nonincreasing over consecutive primes, up to a
 *            bound L; sort by n and pick the record positions of A353898(n) =
 *            prod (floor(log2(e))+2); grow L (capped at the largest seq_t
 *            value) until at least n records are found
 * Range:     u8 n <= 9, u16 n <= 17, u32 n <= 32, u64 n <= 63, u128 n <= 121,
 *            big any n
 * Validated: full, pass, 145 terms through n = 145 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/mem.h"

#define A353899_NP 64

static uint32_t A353899_primes[A353899_NP];
static bool A353899_pinit = false;

static seq_t *A353899_cn = 0;
static seq_t *A353899_ca = 0;
static size_t A353899_cnt = 0;
static size_t A353899_cap = 0;
static seq_t A353899_L;

static seq_t *A353899_rec = 0;
static size_t A353899_nrec = 0;

static void A353899_init_primes(void)
{
    if (A353899_pinit) return;
    size_t c = 0;
    for (uint32_t x = 2; c < A353899_NP; ++x) {
        bool ok = true;
        for (size_t j = 0; j < c; ++j) {
            if (A353899_primes[j] * A353899_primes[j] > x) break;
            if (x % A353899_primes[j] == 0) { ok = false; break; }
        }
        if (ok) A353899_primes[c++] = x;
    }
    A353899_pinit = true;
}

static void A353899_push(seq_t n, seq_t v)
{
    if (A353899_cnt == A353899_cap) {
        size_t nc = A353899_cap ? A353899_cap * 2 : 1024;
        if (A353899_cap == 0) {
            A353899_cn = mem_new(seq_t, nc);
            A353899_ca = mem_new(seq_t, nc);
        } else {
            A353899_cn = mem_resize(seq_t, A353899_cn, nc);
            A353899_ca = mem_resize(seq_t, A353899_ca, nc);
        }
        A353899_cap = nc;
    }
    A353899_cn[A353899_cnt] = n;
    A353899_ca[A353899_cnt] = v;
    ++A353899_cnt;
}

static void A353899_dfs(size_t i, int kmax, seq_t cur_n, seq_t cur_a)
{
    A353899_push(cur_n, cur_a);
    if (i >= A353899_NP) return;
    seq_t L = A353899_L;
    seq_t pw = (seq_t)A353899_primes[i];
    for (int k = 0; k <= kmax; ++k) {
        if (pw > L) break;
        if (cur_n > L / pw) break;
        A353899_dfs(i + 1, k, cur_n * pw, cur_a * (seq_t)(k + 2));
        if (pw > L / pw) break;
        pw = pw * pw;
    }
}

static void A353899_sort(void)
{
    size_t n = A353899_cnt;
    for (size_t gap = n / 2; gap > 0; gap /= 2) {
        for (size_t i = gap; i < n; ++i) {
            seq_t tn = A353899_cn[i];
            seq_t ta = A353899_ca[i];
            size_t j = i;
            while (j >= gap && A353899_cn[j - gap] > tn) {
                A353899_cn[j] = A353899_cn[j - gap];
                A353899_ca[j] = A353899_ca[j - gap];
                j -= gap;
            }
            A353899_cn[j] = tn;
            A353899_ca[j] = ta;
        }
    }
}

seq_t a(idx_t n)
{
    A353899_init_primes();
    if (n >= 1 && (size_t)n <= A353899_nrec) return A353899_rec[(size_t)n - 1];

    seq_t L = (seq_t)1;
    bool last = false;
    for (int iter = 0; iter < 2000; ++iter) {
        seq_t nl = L * (seq_t)8;
        if (nl / (seq_t)8 != L) {
            /* overflow: use the largest representable value as the final bound */
            L = (seq_t)0;
            L -= (seq_t)1;
            last = true;
        } else {
            L = nl;
        }

        A353899_L = L;
        A353899_cnt = 0;
        A353899_dfs(0, 63, (seq_t)1, (seq_t)1);
        A353899_sort();

        size_t nr = 0;
        seq_t best = (seq_t)0;
        for (size_t i = 0; i < A353899_cnt; ++i) {
            if (A353899_ca[i] > best) { best = A353899_ca[i]; ++nr; }
        }
        if ((nr >= (size_t)n || last) && nr > A353899_nrec) {
            if (A353899_rec) mem_free(A353899_rec);
            A353899_rec = mem_new(seq_t, nr);
            size_t c = 0;
            best = (seq_t)0;
            for (size_t i = 0; i < A353899_cnt; ++i) {
                if (A353899_ca[i] > best) {
                    best = A353899_ca[i];
                    A353899_rec[c++] = A353899_cn[i];
                }
            }
            A353899_nrec = nr;
        }
        if (nr >= (size_t)n) return A353899_rec[(size_t)n - 1];
        if (last) return (seq_t)0;
    }
    return (seq_t)0;
}
