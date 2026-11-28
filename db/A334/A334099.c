/*
 * A334099  The least k for which A329697(k) = n; Position of first occurrence
 *          of n (and also records) in A329697.
 * https://oeis.org/A334099
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(0) = 1; for n >= 1, a(n) = min( min_{1<=i<=n/2} a(i)*a(n-i),
 *            least prime p with A329697(p) = n ). This holds because A329697
 *            is totally additive, with A329697(2) = 0 and A329697(p) = 1 +
 *            A329697(p-1) for odd primes p. The code searches for that prime:
 *            primes p = 2^e*m+1, with m odd and A329697(...
 * Range:     u8 n <= 5, u16 n <= 12, u32 n <= 23, u64 n <= 23, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 23 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t *A334099_lv[64];
static size_t A334099_lvn[64], A334099_lvc[64];
static uint64_t A334099_am[64];
static int A334099_known = 0;          /* A334099_am[0..known-1] valid */

static int A334099_mode = 0;           /* 0: collect primes, 1: minimise */
static int A334099_tgt = 0;            /* level being collected in mode 0 */
static uint64_t A334099_gb = 0;        /* bound on odd m being enumerated */
static uint64_t A334099_pb = 0;        /* bound on primes p = 2^e m + 1 */
static uint64_t A334099_best = 0;

static uint64_t A334099_mulmod(uint64_t a, uint64_t b, uint64_t m)
{
    return (uint64_t)((unsigned __int128)a * b % m);
}

static uint64_t A334099_powmod(uint64_t b, uint64_t e, uint64_t m)
{
    uint64_t r = 1;
    b %= m;
    while (e) {
        if (e & 1) r = A334099_mulmod(r, b, m);
        b = A334099_mulmod(b, b, m);
        e >>= 1;
    }
    return r;
}

static bool A334099_isprime(uint64_t n)
{
    static const uint64_t bs[12] = {2,3,5,7,11,13,17,19,23,29,31,37};
    if (n < 2) return false;
    for (int i = 0; i < 12; i++) {
        if (n == bs[i]) return true;
        if (n % bs[i] == 0) return false;
    }
    uint64_t d = n - 1;
    int s = 0;
    while ((d & 1) == 0) { d >>= 1; s++; }
    for (int i = 0; i < 12; i++) {
        uint64_t x = A334099_powmod(bs[i], d, n);
        if (x == 1 || x == n - 1) continue;
        bool comp = true;
        for (int r = 1; r < s; r++) {
            x = A334099_mulmod(x, x, n);
            if (x == n - 1) { comp = false; break; }
        }
        if (comp) return false;
    }
    return true;
}

static void A334099_push(int lvl, uint64_t q)
{
    if (A334099_lvn[lvl] == A334099_lvc[lvl]) {
        A334099_lvc[lvl] = A334099_lvc[lvl] ? A334099_lvc[lvl] * 2 : 256;
        A334099_lv[lvl] = (uint64_t *)realloc(A334099_lv[lvl],
                              A334099_lvc[lvl] * sizeof(uint64_t));
    }
    A334099_lv[lvl][A334099_lvn[lvl]++] = q;
}

static void A334099_emit(uint64_t m)
{
    if (A334099_pb < 3) return;
    uint64_t lim = A334099_pb - 1;      /* need t = 2^e m <= lim */
    if (m > lim / 2) return;
    uint64_t t = m * 2;
    for (;;) {
        if (A334099_isprime(t + 1)) {
            if (A334099_mode == 0) {
                A334099_push(A334099_tgt, t + 1);
            } else if (t + 1 < A334099_best) {
                A334099_best = t + 1;
                A334099_pb = A334099_best - 1;
                A334099_gb = (A334099_best - 1) / 2;
                return;
            }
        }
        lim = A334099_pb - 1;
        if (t > lim / 2) break;
        t *= 2;
    }
}

static size_t A334099_lb(const uint64_t *v, size_t n, uint64_t x)
{
    size_t lo = 0, hi = n;
    while (lo < hi) {
        size_t mid = (lo + hi) / 2;
        if (v[mid] < x) lo = mid + 1; else hi = mid;
    }
    return lo;
}

/* enumerate odd m <= gb with level rem, prime factors nondecreasing >= last */
static void A334099_gen(int rem, uint64_t prod, uint64_t last)
{
    if (rem == 0) { A334099_emit(prod); return; }
    for (int l = 1; l <= rem; l++) {
        uint64_t cap = A334099_gb / prod;
        uint64_t qmax = cap / A334099_am[rem - l];
        if (qmax < last || qmax < 3) continue;
        const uint64_t *v = A334099_lv[l];
        size_t n = A334099_lvn[l];
        for (size_t i = A334099_lb(v, n, last); i < n; i++) {
            uint64_t q = v[i];
            cap = A334099_gb / prod;
            qmax = cap / A334099_am[rem - l];
            if (q > qmax) break;
            A334099_gen(rem - l, prod * q, q);
        }
    }
}

static int A334099_cmp(const void *x, const void *y)
{
    uint64_t a = *(const uint64_t *)x, b = *(const uint64_t *)y;
    return a < b ? -1 : (a > b ? 1 : 0);
}

static uint64_t A334099_compute(int n)
{
    if (n == 0) return 1;
    if (n == 1) return 3;
    uint64_t best = UINT64_MAX;
    for (int i = 1; i <= n / 2; i++) {
        unsigned __int128 pr = (unsigned __int128)A334099_am[i] * A334099_am[n - i];
        if (pr < best) best = (uint64_t)pr;
    }
    uint64_t L = (best - 1) / 2;
    for (int j = 0; j < 64; j++) A334099_lvn[j] = 0;
    A334099_mode = 0;
    for (int j = 1; j < n; j++) {
        uint64_t Pj = L >> (n - 1 - j);
        A334099_tgt = j;
        A334099_pb = Pj;
        A334099_gb = Pj >> 1;
        if (A334099_gb >= 1) A334099_gen(j - 1, 1, 0);
        if (A334099_lvn[j] > 1)
            qsort(A334099_lv[j], A334099_lvn[j], sizeof(uint64_t), A334099_cmp);
    }
    A334099_mode = 1;
    A334099_best = best;
    A334099_pb = best - 1;
    A334099_gb = L;
    A334099_gen(n - 1, 1, 0);
    best = A334099_best;
    for (int j = 0; j < 64; j++) {
        free(A334099_lv[j]);
        A334099_lv[j] = 0;
        A334099_lvn[j] = A334099_lvc[j] = 0;
    }
    return best;
}

seq_t a(idx_t n)
{
    if (n >= 41) return (seq_t)0;
    while (A334099_known <= (int)n) {
        A334099_am[A334099_known] = A334099_compute(A334099_known);
        A334099_known++;
    }
    return (seq_t)A334099_am[n];
}
