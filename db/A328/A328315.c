/*
 * A328315  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A328099(i) = A328099(j) for all i, j.
 * https://oeis.org/A328315
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of distinct values among A328099(1..j), where j is
 *            the first index with A328099(j) = A328099(n); A328099(n) =
 *            min(A003415(n), A276086(n)) (restricted growth transform)
 * Range:     u8 n <= 95, u16 n <= 13823, u32 n <= 42152, u64 n <= 42014,
 *            u128 n <= 42955, big n <= 20562
 * Validated: full, timeout, 20562 terms through n = 20562 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t A328099_A003415(idx_t n) {
    if (n < 2) return 0;
    seq_t res = 0;
    idx_t rem = n;
    for (idx_t p = 2; p * p <= rem; p++) {
        int e = 0;
        while (rem % p == 0) { rem /= p; e++; }
        if (e > 0) res += (seq_t)(n / p) * (seq_t)e;
    }
    if (rem > 1) res += (seq_t)(n / rem);
    return res;
}

static seq_t A328099_a(idx_t n) {
    static const unsigned pr[20] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71};
    seq_t d = A328099_A003415(n);
    idx_t m = n;
    seq_t x = 1;
    int k;
    for (k = 0; k < 20 && m > 0; k++) {
        unsigned dig = (unsigned)(m % pr[k]);
        m /= pr[k];
        for (unsigned j = 0; j < dig; j++) {
            if (x > d / (seq_t)pr[k]) return d;
            x *= (seq_t)pr[k];
        }
    }
    return x < d ? x : d;
}

static void A328315_sift(seq_t *w, size_t start, size_t end) {
    size_t root = start;
    while (2 * root + 1 < end) {
        size_t child = 2 * root + 1;
        if (child + 1 < end && w[child] < w[child + 1]) child++;
        if (w[root] < w[child]) {
            seq_t t = w[root]; w[root] = w[child]; w[child] = t;
            root = child;
        } else return;
    }
}

seq_t a(idx_t n) {
    size_t N = (size_t)n;
    seq_t *v = mem_new(seq_t, N + 1);
    for (size_t i = 1; i <= N; i++) v[i] = A328099_a((idx_t)i);
    size_t j = 1;
    while (!(v[j] == v[N])) j++;
    /* sort copy of v[1..j] into w[0..j-1] */
    seq_t *w = mem_new(seq_t, j);
    for (size_t i = 0; i < j; i++) w[i] = v[i + 1];
    for (size_t s = j / 2; s-- > 0;) A328315_sift(w, s, j);
    for (size_t e = j; e-- > 1;) {
        seq_t t = w[0]; w[0] = w[e]; w[e] = t;
        A328315_sift(w, 0, e);
    }
    size_t cnt = 1;
    for (size_t i = 1; i < j; i++)
        if (!(w[i] == w[i - 1])) cnt++;
    mem_free(w);
    mem_free(v);
    return (seq_t)cnt;
}
