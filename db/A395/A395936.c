/*
 * A395936  Numbers of the form (A004186(k)-A004185(k))/9; i.e., numbers
 *          occurring in A151950.
 * https://oeis.org/A395936
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th smallest distinct value of
 *            (A004186(k)-A004185(k))/9, k>=0; computed by enumerating digit
 *            multisets of increasing length and sorting
 * Range:     u8 n <= 12, u16 n <= 99, u32 n <= 2063, u64 n <= 3995,
 *            u128 n <= 3995, big any n
 * Validated: full, pass, 3995 terms through n = 3995 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A395936_vals = 0;
static long long A395936_cnt = 0;
static long long A395936_safe = 0;
static bool A395936_done = false;

static seq_t *A395936_new = 0;
static long long A395936_pos = 0;
static bool A395936_ovf = false;
static int A395936_c[10];

static void A395936_leaf(void) {
    seq_t desc = 0, asc = 0;
    for (int d = 9; d >= 0; d--) {
        for (int j = 0; j < A395936_c[d]; j++) {
            seq_t nr = desc * 10 + d;
            if ((nr - d) / 10 != desc) { A395936_ovf = true; return; }
            desc = nr;
        }
    }
    for (int d = 1; d <= 9; d++) {
        for (int j = 0; j < A395936_c[d]; j++) {
            seq_t nr = asc * 10 + d;
            if ((nr - d) / 10 != asc) { A395936_ovf = true; return; }
            asc = nr;
        }
    }
    if (desc < asc) return;
    A395936_new[A395936_pos++] = (desc - asc) / 9;
}

static void A395936_rec(int d, int rem) {
    if (d == 0) {
        A395936_c[0] = rem;
        A395936_leaf();
        return;
    }
    for (int k = 0; k <= rem; k++) {
        A395936_c[d] = k;
        A395936_rec(d - 1, rem - k);
    }
}

static void A395936_sift(seq_t *h, long long start, long long end) {
    long long root = start;
    while (2 * root + 1 <= end) {
        long long ch = 2 * root + 1;
        if (ch + 1 <= end && h[ch] < h[ch + 1]) ch++;
        if (h[root] < h[ch]) {
            seq_t t = h[root]; h[root] = h[ch]; h[ch] = t;
            root = ch;
        } else return;
    }
}

static void A395936_sort(seq_t *h, long long n) {
    if (n < 2) return;
    for (long long s = (n - 2) / 2; s >= 0; s--) A395936_sift(h, s, n - 1);
    for (long long e = n - 1; e > 0; e--) {
        seq_t t = h[0]; h[0] = h[e]; h[e] = t;
        A395936_sift(h, 0, e - 1);
    }
}

static long long A395936_binom(int n, int k) {
    long long r = 1;
    for (int i = 1; i <= k; i++) r = r * (n - k + i) / i;
    return r;
}

static void A395936_extend_to(long long n) {
    static int L = 0;
    while (!A395936_done && A395936_safe < n) {
        L++;
        if (L > 40) { A395936_done = true; break; }
        long long add = A395936_binom(L + 9, 9);
        long long tot = A395936_cnt + add + 1;
        A395936_new = mem_new(seq_t, tot);
        A395936_pos = 0;
        if (L == 1) A395936_new[A395936_pos++] = 0;
        for (long long i = 0; i < A395936_cnt; i++) A395936_new[A395936_pos++] = A395936_vals[i];
        if (A395936_vals) mem_free(A395936_vals);
        A395936_rec(9, L);
        A395936_vals = A395936_new;
        A395936_sort(A395936_vals, A395936_pos);
        long long m = 0;
        for (long long i = 0; i < A395936_pos; i++) {
            if (m == 0 || A395936_vals[i] != A395936_vals[m - 1]) A395936_vals[m++] = A395936_vals[i];
        }
        A395936_cnt = m;
        // safe bound: values with 9v < 10^L - 1
        seq_t P = 1;
        bool pov = A395936_ovf;
        for (int i = 0; i < L && !pov; i++) {
            seq_t np = P * 10;
            if (np / 10 != P) pov = true;
            P = np;
        }
        if (pov) {
            A395936_safe = A395936_cnt;
            A395936_done = true;
        } else {
            seq_t lim = (P - 1) / 9;
            long long s = 0;
            while (s < A395936_cnt && A395936_vals[s] < lim) s++;
            A395936_safe = s;
        }
    }
}

seq_t a(idx_t n) {
    long long k = (long long)n;
    if (k < 1) return 0;
    A395936_extend_to(k);
    if (k > A395936_cnt) return 0;
    return A395936_vals[k - 1];
}
