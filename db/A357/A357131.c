/*
 * A357131  Numbers m such that A010888(m) = A031347(m) = A031286(m) =
 *          A031346(m); only the least of the anagrams are considered.
 * https://oeis.org/A357131
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(1)=0; for n>=2, a(n) = n-th least number m (digits sorted
 *            ascending, no digit 0) with
 *            A010888(m)=A031347(m)=A031286(m)=A031346(m); found by search
 *            over digit multisets (repunit of 1s plus at most 10 digits >=
 *            2), ordered by length, then number of non-1 digits, then
 *            lexicographically
 * Range:     u8 n <= 2, u16 n <= 3, u32 n <= 9, u64 n <= 13, u128 n <= 13,
 *            big any n
 * Validated: partial, pass, 14 terms through n = 14 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

#define A357131_MAXT 64
#define A357131_MAXK 10
#define A357131_MAXL 100

static int A357131_L, A357131_k, A357131_need, A357131_found;
static int A357131_dig[A357131_MAXK + 2];
static int A357131_termL[A357131_MAXT], A357131_termK[A357131_MAXT];
static int A357131_termD[A357131_MAXT][A357131_MAXK + 2];

static uint64_t A357131_dprod(uint64_t x) {
    uint64_t p = 1;
    while (x > 0) { p *= x % 10; x /= 10; }
    return p;
}

static void A357131_eval(int s, uint64_t P) {
    int L = A357131_L, k = A357131_k;
    int tot = (L - k) + s;
    int d = tot % 9;
    if (d == 0) d = 9;
    int ap = 1;
    int t = tot;
    while (t >= 10) {
        int sm = 0;
        while (t > 0) { sm += t % 10; t /= 10; }
        t = sm;
        ap++;
    }
    if (ap != d) return;
    int mp = 1;
    uint64_t x = P;
    while (x >= 10) { x = A357131_dprod(x); mp++; }
    if (mp != d || x != (uint64_t)d) return;
    int idx = A357131_found++;
    A357131_termL[idx] = L;
    A357131_termK[idx] = k;
    for (int i = 0; i < k; i++) A357131_termD[idx][i] = A357131_dig[i];
}

static void A357131_gen(int pos, int mind, int s, uint64_t P) {
    if (A357131_found >= A357131_need) return;
    if (pos == A357131_k) { A357131_eval(s, P); return; }
    for (int d = mind; d <= 9; d++) {
        A357131_dig[pos] = d;
        A357131_gen(pos + 1, d, s + d, P * (uint64_t)d);
        if (A357131_found >= A357131_need) return;
    }
}

static int A357131_scan(int need) {
    A357131_found = 0;
    A357131_need = need;
    for (int L = 2; L <= A357131_MAXL && A357131_found < need; L++) {
        for (int k = 0; k <= A357131_MAXK && k <= L && A357131_found < need; k++) {
            A357131_L = L;
            A357131_k = k;
            A357131_gen(0, 2, 0, 1);
        }
    }
    return A357131_found;
}

seq_t a(idx_t n) {
    if (n <= 1) return (seq_t)0;
    static int have = 0;      /* terms cached (excluding a(1)) */
    static bool exhausted = false;
    int need = (int)(n - 1);
    if (need > A357131_MAXT) return (seq_t)0;
    if (need > have && !exhausted) {
        int want = need < 16 ? 16 : need;
        if (want > A357131_MAXT) want = A357131_MAXT;
        have = A357131_scan(want);
        if (have < want) exhausted = true;
    }
    if (need > have) return (seq_t)0;
    int i = need - 1;
    seq_t v = (seq_t)0;
    int ones = A357131_termL[i] - A357131_termK[i];
    for (int j = 0; j < ones; j++) v = v * (seq_t)10 + (seq_t)1;
    for (int j = 0; j < A357131_termK[i]; j++) v = v * (seq_t)10 + (seq_t)A357131_termD[i][j];
    return v;
}
