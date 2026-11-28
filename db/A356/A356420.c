/*
 * A356420  Integers k such that for some m >= 0, psi(k) = rad(k)^m, where
 *          psi(k) = A001615(k) and rad(k) = A007947(k).
 * https://oeis.org/A356420
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search. k is a term iff the prime set S of k is closed (every
 *            prime factor of p+1, p in S, is in S) and k = Product_{q in S}
 *            q^(m+1-T_q), where T_q = Sum_{p in S} v_q(p+1) and m >= max T_q.
 *            The closed sets S are built by DFS over increasing primes. Since
 *            T_2 >= |S|, k >= rad^|S|/c, which prunes t...
 * Range:     u8 n <= 2, u16 n <= 6, u32 n <= 20, u64 n <= 29, u128 n <= 29,
 *            big any n
 * Validated: partial, pass, 29 terms through n = 29 (2026-11-21)
 * Helpers:   is_prime_u64, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"
#include "../utils/is_prime_u64.h"

static uint64_t A356420_S[64];
static int A356420_ns;
static seq_t A356420_B;
static seq_t *A356420_res;
static size_t A356420_cnt, A356420_cap;

static void A356420_push(seq_t k) {
    if (A356420_cnt == A356420_cap) {
        size_t nc = A356420_cap ? A356420_cap * 2 : 256;
        A356420_res = mem_resize(seq_t, A356420_res, nc);
        A356420_cap = nc;
    }
    A356420_res[A356420_cnt++] = k;
}

/* true if x^e > B */
static bool A356420_pow_gt(seq_t x, int e, seq_t B) {
    seq_t r = 1;
    for (int i = 0; i < e; i++) {
        if (r > B / x) return true;
        r *= x;
    }
    return false;
}

/* largest x with x^e <= B */
static seq_t A356420_iroot(seq_t B, int e) {
    if (B < 1) return 0;
    seq_t lo = 1, hi = B;
    while (lo < hi) {
        seq_t mid = lo + (hi - lo + 1) / 2;
        if (!A356420_pow_gt(mid, e, B)) lo = mid; else hi = mid - 1;
    }
    return lo;
}

static void A356420_process(void) {
    int ns = A356420_ns;
    int T[64];
    int i, j;
    for (i = 0; i < ns; i++) T[i] = 0;
    for (j = 0; j < ns; j++) {
        uint64_t v = A356420_S[j] + 1;
        for (i = 0; i < ns; i++) {
            uint64_t q = A356420_S[i];
            while (v % q == 0) { v /= q; T[i]++; }
        }
    }
    int maxT = 0;
    for (i = 0; i < ns; i++) if (T[i] > maxT) maxT = T[i];
    for (int m = maxT;; m++) {
        seq_t k = 1;
        bool over = false;
        for (i = 0; i < ns && !over; i++) {
            int e = m + 1 - T[i];
            seq_t q = (seq_t)A356420_S[i];
            for (int t = 0; t < e; t++) {
                if (k > A356420_B / q) { over = true; break; }
                k *= q;
            }
        }
        if (over) break;
        A356420_push(k);
    }
}

static void A356420_gen(int idx, seq_t cur, seq_t lim1, uint64_t **out, size_t *n, size_t *cap) {
    if (idx == A356420_ns) {
        if (cur - 1 > (seq_t)A356420_S[A356420_ns - 1] && is_prime_u64((uint64_t)(cur - 1))) {
            if (*n == *cap) {
                *cap = *cap ? *cap * 2 : 64;
                *out = (uint64_t *)realloc(*out, *cap * sizeof(uint64_t));
            }
            (*out)[(*n)++] = (uint64_t)(cur - 1);
        }
        return;
    }
    seq_t q = (seq_t)A356420_S[idx];
    for (;;) {
        A356420_gen(idx + 1, cur, lim1, out, n, cap);
        if (cur > lim1 / q) break;
        cur *= q;
    }
}

static void A356420_dfs(seq_t rad) {
    A356420_process();
    if (A356420_ns >= 63) return;
    /* adding prime p: new set size ns+1 needs (rad*p)^ns <= B */
    seq_t R = A356420_iroot(A356420_B, A356420_ns);
    seq_t pmax = R / rad;
    if (pmax <= (seq_t)A356420_S[A356420_ns - 1]) return;
    seq_t lim1 = pmax + 1;
    uint64_t *cand = NULL;
    size_t n = 0, cap = 0;
    A356420_gen(0, 1, lim1, &cand, &n, &cap);
    for (size_t i = 1; i < n; i++) {
        uint64_t x = cand[i];
        size_t j = i;
        while (j > 0 && cand[j - 1] > x) { cand[j] = cand[j - 1]; j--; }
        cand[j] = x;
    }
    for (size_t i = 0; i < n; i++) {
        seq_t p = (seq_t)cand[i];
        if (p > pmax) break;
        A356420_S[A356420_ns++] = cand[i];
        A356420_dfs(rad * p);
        A356420_ns--;
    }
    free(cand);
}

seq_t a(idx_t n) {
    if (n == 1) return 1;
    seq_t B = 64;
    for (;;) {
        A356420_B = B;
        A356420_res = NULL;
        A356420_cnt = 0;
        A356420_cap = 0;
        A356420_push(1);
        A356420_S[0] = 2;
        A356420_S[1] = 3;
        A356420_ns = 2;
        A356420_dfs(6);
        if ((idx_t)A356420_cnt >= n) {
            size_t c = A356420_cnt;
            for (size_t i = 1; i < c; i++) {
                seq_t x = A356420_res[i];
                size_t j = i;
                while (j > 0 && A356420_res[j - 1] > x) { A356420_res[j] = A356420_res[j - 1]; j--; }
                A356420_res[j] = x;
            }
            seq_t r = A356420_res[(size_t)(n - 1)];
            mem_free(A356420_res);
            A356420_res = NULL;
            return r;
        }
        mem_free(A356420_res);
        A356420_res = NULL;
        if (B * 4 / 4 != B) return 0;
        B *= 4;
    }
}
