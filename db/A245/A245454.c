/*
 * A245454  Self-inverse permutation of nonnegative integers,
 *          A075158-conjugate of blue code: a(n) = 1 +
 *          A075157(A193231(A075158(n-1))).
 * https://oeis.org/A245454
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 1 + A075157(A193231(A075158(n-1)))
 * Range:     u8 n <= 18, u16 n <= 30, u32 n <= 66, u64 n <= 148,
 *            u128 n <= 232, big any n
 * Validated: full, pass, 512 terms through n = 512 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#define A245454_NP 1024
#define A245454_LIM 8200

static unsigned int A245454_pr[A245454_NP];
static int A245454_ready = 0;

static void A245454_init(void)
{
    if (A245454_ready) return;
    static bool comp[A245454_LIM + 1];
    size_t c = 0;
    for (int i = 2; i <= A245454_LIM && c < A245454_NP; ++i) {
        if (!comp[i]) {
            A245454_pr[c++] = (unsigned int)i;
            for (int j = i * 2; j <= A245454_LIM; j += i) comp[j] = true;
        }
    }
    A245454_ready = 1;
}

/* A075158(m-1): encode prime exponents of m as binary run lengths */
static seq_t A245454_A075158(idx_t m)
{
    int ex[A245454_NP];
    for (int i = 0; i < A245454_NP; ++i) ex[i] = 0;
    int pmax = -1;
    idx_t tmp = m;
    for (int i = 0; i < A245454_NP; ++i) {
        idx_t p = (idx_t)A245454_pr[i];
        if (p * p > tmp) break;
        int e = 0;
        while (tmp % p == 0) { tmp /= p; ++e; }
        if (e) { ex[i] = e; pmax = i; }
    }
    if (tmp > 1) {
        int lo = 0, hi = A245454_NP;
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            if ((idx_t)A245454_pr[mid] < tmp) lo = mid + 1; else hi = mid;
        }
        if (lo < A245454_NP && (idx_t)A245454_pr[lo] == tmp) {
            ex[lo] = 1;
            if (lo > pmax) pmax = lo;
        } else {
            return (seq_t)0; /* prime beyond table */
        }
    }
    seq_t result = 0;
    if (pmax < 0) return result;
    for (int i = 0; i < ex[pmax]; ++i) result = (result << 1) | 1;
    int zero = 1;
    for (int idx = pmax - 1; idx >= 0; --idx) {
        int cnt = ex[idx] + 1;
        for (int j = 0; j < cnt; ++j) {
            if (zero) result = result << 1;
            else result = (result << 1) | 1;
        }
        zero ^= 1;
    }
    return result;
}

static seq_t A245454_A193231(seq_t n)
{
    seq_t res = 0, mask = 1, t = n;
    while (t != 0) {
        if ((t & 1) != 0) res ^= mask;
        mask = (mask << 1) ^ mask;
        t >>= 1;
    }
    return res;
}

/* returns A075157(n) + 1 */
static seq_t A245454_A075157_plus1(seq_t n)
{
    int run_len[A245454_NP];
    int run_bit[A245454_NP];
    int k = 0;
    seq_t tmp = n;
    while (tmp != 0 && k < A245454_NP) {
        int bit = (int)(tmp & 1);
        int len = 0;
        while (tmp != 0 && (int)(tmp & 1) == bit) { len++; tmp >>= 1; }
        run_len[k] = len;
        run_bit[k] = bit;
        k++;
    }
    seq_t prod = 1;
    for (int i = 0; i < k; ++i) {
        int e = (i == k - 1 && run_bit[i] == 1) ? run_len[i] : run_len[i] - 1;
        for (int j = 0; j < e; ++j) prod *= (seq_t)A245454_pr[i];
    }
    return prod;
}

seq_t a(idx_t n)
{
    A245454_init();
    seq_t x = A245454_A075158(n);
    seq_t y = A245454_A193231(x);
    return A245454_A075157_plus1(y);
}
