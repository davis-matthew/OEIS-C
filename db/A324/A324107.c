/*
 * A324107  Fixed points of A324106, where A324106 is a multiplicative
 *          function with A324106(p^e) = A005940(p^e).
 * https://oeis.org/A324107
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k with A324106(k) = k, where A324106 is
 *            multiplicative with A324106(p^e) = A005940(p^e); found by
 *            scanning k upward
 * Range:     u8 n <= 29, u16 n <= 66, u32 n <= 66, u64 n <= 66, u128 n <= 66,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 66 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static uint64_t A324107_pr[80];
static int A324107_np = 0;

static void A324107_init(void) {
    if (A324107_np) return;
    uint64_t c = 2;
    while (A324107_np < 80) {
        bool ok = true;
        for (int j = 0; j < A324107_np && A324107_pr[j] * A324107_pr[j] <= c; j++)
            if (c % A324107_pr[j] == 0) { ok = false; break; }
        if (ok) A324107_pr[A324107_np++] = c;
        c++;
    }
}

/* A005940(q), returns 0 if the value exceeds lim */
static uint64_t A324107_doudna(uint64_t q, uint64_t lim) {
    uint64_t m = q - 1, r = 1;
    int i = 1;
    while (m > 0) {
        if (m & 1) {
            uint64_t p = A324107_pr[i - 1];
            if (r > lim / p) return 0;
            r *= p;
            m = (m - 1) / 2;
        } else {
            m /= 2;
            i++;
        }
    }
    return r;
}

static bool A324107_fixed(uint64_t k) {
    uint64_t m = k, res = 1;
    for (uint64_t d = 2; d <= m / d; d++) {
        if (m % d == 0) {
            uint64_t q = 1;
            while (m % d == 0) { m /= d; q *= d; }
            uint64_t v = A324107_doudna(q, k / res);
            if (v == 0) return false;
            res *= v;
        }
    }
    if (m > 1) {
        uint64_t v = A324107_doudna(m, k / res);
        if (v == 0) return false;
        res *= v;
    }
    return res == k;
}

#define A324107_CAP 8192
static uint64_t A324107_memo[A324107_CAP];
static uint64_t A324107_cnt = 0;      /* terms stored */
static uint64_t A324107_last = 0;     /* last k scanned */

seq_t a(idx_t n) {
    A324107_init();
    if (A324107_cnt == 0) { A324107_last = 0; }
    if (n >= 1 && n <= A324107_cnt) return (seq_t)A324107_memo[n - 1];
    uint64_t k = A324107_last;
    uint64_t cnt = A324107_cnt;
    if (cnt == 0) {
        k = 1;
        A324107_memo[0] = 1;
        cnt = 1;
        A324107_cnt = 1;
        A324107_last = 1;
    }
    while (cnt < (uint64_t)n) {
        k++;
        if (A324107_fixed(k)) {
            cnt++;
            if (cnt <= A324107_CAP) {
                A324107_memo[cnt - 1] = k;
                A324107_cnt = cnt;
                A324107_last = k;
            }
        }
    }
    return (seq_t)k;
}
