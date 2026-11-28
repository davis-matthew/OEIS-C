/*
 * A131117  Where record values of A003415 occur.
 * https://oeis.org/A131117
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search. a(n) is the n-th m where A003415(m) sets a new record.
 *            Every m = q*2^e (q odd, q < 1024) is visited in increasing
 *            order, and its derivative m' = 2^(e-1)*(e*q + 2*q') is compared
 *            exactly with the current record
 * Range:     u8 n <= 14, u16 n <= 49, u32 n <= 185, u64 n <= 250,
 *            u128 n <= 250, big any n
 * Validated: full, pass, 250 terms through n = 250 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

#define A131117_NS 512

static unsigned long long A131117_deriv_small(unsigned long long n) {
    if (n < 2) return 0;
    unsigned long long r = 0, rem = n;
    for (unsigned long long p = 2; p * p <= rem; p++) {
        int ex = 0;
        while (rem % p == 0) { rem /= p; ex++; }
        if (ex) r += (n / p) * (unsigned long long)ex;
    }
    if (rem > 1) r += n / rem;
    return r;
}

/* is K1*2^e1 > K2*2^e2 ? (K small, < 2^20) */
static bool A131117_gt(unsigned long long K1, int e1, unsigned long long K2, int e2) {
    if (K1 == 0) return false;
    if (K2 == 0) return true;
    int d = e1 - e2;
    if (d >= 0) {
        if (d >= 40) return true;
        return (K1 << d) > K2;
    }
    d = -d;
    if (d >= 40) return false;
    return K1 > (K2 << d);
}

seq_t a(idx_t n) {
    if (n <= 1) return 0;
    static seq_t cur[A131117_NS];
    static int ex[A131117_NS];
    static bool done[A131117_NS];
    static unsigned long long dm[A131117_NS];
    for (int i = 0; i < A131117_NS; i++) {
        unsigned long long q = 2ULL * (unsigned long long)i + 1;
        ex[i] = 0;
        done[i] = false;
        dm[i] = A131117_deriv_small(q);
        /* build q in seq_t, detecting overflow for narrow types */
        seq_t c = (seq_t)0;
        for (int b = 9; b >= 0; b--) {
            seq_t nc = c * 2;
            if (nc / 2 != c) { done[i] = true; break; }
            c = nc;
            if ((q >> b) & 1ULL) c += 1;
        }
        if (c == (seq_t)0) done[i] = true;
        cur[i] = c;
    }
    unsigned long long bestK = 0;
    int beste = 0;
    idx_t count = 1;
    for (;;) {
        int bi = -1;
        for (int i = 0; i < A131117_NS; i++) {
            if (done[i]) continue;
            if (bi < 0 || cur[i] < cur[bi]) bi = i;
        }
        if (bi < 0) return 0;
        unsigned long long q = 2ULL * (unsigned long long)bi + 1;
        unsigned long long K;
        int e;
        if (ex[bi] == 0) { K = dm[bi]; e = 0; }
        else { K = (unsigned long long)ex[bi] * q + 2ULL * dm[bi]; e = ex[bi] - 1; }
        seq_t val = cur[bi];
        if (A131117_gt(K, e, bestK, beste)) {
            bestK = K; beste = e;
            count++;
            if (count == n) return val;
        }
        seq_t nxt = val * 2;
        if (nxt / 2 != val) done[bi] = true;
        else { cur[bi] = nxt; ex[bi]++; }
    }
}
