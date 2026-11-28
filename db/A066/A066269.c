/*
 * A066269  Indices of primes in A066268.
 * https://oeis.org/A066269
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, hard, more, bref
 * Formula:   search: a(n) = n-th m such that A066268(m) = (Product_{k=1..m}
 *            primorial(k)) - 1 is prime (exact trial division when it fits in
 *            32 bits, otherwise a multi-base Fermat test using built-in
 *            multi-precision Montgomery arithmetic)
 * Range:     u8 n <= 3, u16 n <= 3, u32 n <= 3, u64 n <= 3, u128 n <= 3,
 *            big any n
 * Validated: partial, pass, 3 terms through n = 3 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

#define A066269_K    192          /* limbs of 32 bits: enough for m <= A066269_MLIM */
#define A066269_MLIM 40           /* search bound on m (next term is known to be > 450) */

static uint32_t A066269_N[A066269_K];
static int      A066269_k = 0;
static uint32_t A066269_n0inv = 0;

static int A066269_cmp(const uint32_t *x, const uint32_t *y, int k)
{
    for (int i = k - 1; i >= 0; --i) {
        if (x[i] != y[i]) return (x[i] > y[i]) ? 1 : -1;
    }
    return 0;
}

static uint32_t A066269_sub(uint32_t *x, const uint32_t *y, int k)
{
    uint64_t borrow = 0;
    for (int i = 0; i < k; ++i) {
        uint64_t s = (uint64_t)x[i] - y[i] - borrow;
        x[i] = (uint32_t)s;
        borrow = (s >> 63) & 1u;
    }
    return (uint32_t)borrow;
}

/* out = a*b*R^{-1} mod N  (R = 2^(32k)); out may alias a or b */
static void A066269_montmul(uint32_t *out, const uint32_t *a, const uint32_t *b)
{
    int k = A066269_k;
    const uint32_t *N = A066269_N;
    uint32_t t[A066269_K + 2];
    for (int i = 0; i < k + 2; ++i) t[i] = 0;
    for (int i = 0; i < k; ++i) {
        uint64_t c = 0, s;
        for (int j = 0; j < k; ++j) {
            s = (uint64_t)t[j] + (uint64_t)a[j] * b[i] + c;
            t[j] = (uint32_t)s;
            c = s >> 32;
        }
        s = (uint64_t)t[k] + c;
        t[k] = (uint32_t)s;
        t[k + 1] = (uint32_t)(s >> 32);
        uint32_t mq = t[0] * A066269_n0inv;
        s = (uint64_t)t[0] + (uint64_t)mq * N[0];
        c = s >> 32;
        for (int j = 1; j < k; ++j) {
            s = (uint64_t)t[j] + (uint64_t)mq * N[j] + c;
            t[j - 1] = (uint32_t)s;
            c = s >> 32;
        }
        s = (uint64_t)t[k] + c;
        t[k - 1] = (uint32_t)s;
        c = s >> 32;
        t[k] = t[k + 1] + (uint32_t)c;
        t[k + 1] = 0;
    }
    if (t[k] != 0 || A066269_cmp(t, N, k) >= 0) A066269_sub(t, N, k);
    for (int i = 0; i < k; ++i) out[i] = t[i];
}

/* x = x*b mod N, x < N, b small */
static void A066269_mulsmall_mod(uint32_t *x, uint32_t b)
{
    int k = A066269_k;
    uint64_t c = 0;
    for (int j = 0; j < k; ++j) {
        uint64_t s = (uint64_t)x[j] * b + c;
        x[j] = (uint32_t)s;
        c = s >> 32;
    }
    uint32_t hi = (uint32_t)c;
    while (hi != 0 || A066269_cmp(x, A066269_N, k) >= 0) {
        hi -= A066269_sub(x, A066269_N, k);
    }
}

/* x = 2x mod N, x < N */
static void A066269_dbl_mod(uint32_t *x)
{
    int k = A066269_k;
    uint32_t carry = 0;
    for (int j = 0; j < k; ++j) {
        uint32_t nc = x[j] >> 31;
        x[j] = (x[j] << 1) | carry;
        carry = nc;
    }
    if (carry || A066269_cmp(x, A066269_N, k) >= 0) A066269_sub(x, A066269_N, k);
}

/* Fermat test base b on the odd modulus A066269_N (N > b) */
static bool A066269_fermat(uint32_t b)
{
    int k = A066269_k;
    uint32_t rm[A066269_K], y[A066269_K];
    for (int i = 0; i < k; ++i) rm[i] = 0;
    rm[0] = 1;
    for (int i = 0; i < 32 * k; ++i) A066269_dbl_mod(rm);   /* R mod N */
    for (int i = 0; i < k; ++i) y[i] = rm[i];
    /* exponent N-1: N is odd, so just clear bit 0 */
    for (int bi = 32 * k - 1; bi >= 0; --bi) {
        A066269_montmul(y, y, y);
        uint32_t limb = A066269_N[bi / 32];
        if (bi == 0) limb &= ~(uint32_t)1;
        if ((limb >> (bi % 32)) & 1u) A066269_mulsmall_mod(y, b);
    }
    return A066269_cmp(y, rm, k) == 0;
}

static bool A066269_probable_prime(void)
{
    int k = A066269_k;
    if (k == 1) {
        uint32_t v = A066269_N[0];
        if (v < 2) return false;
        if (v % 2 == 0) return v == 2;
        for (uint32_t d = 3; (uint64_t)d * d <= v; d += 2)
            if (v % d == 0) return false;
        return true;
    }
    if ((A066269_N[0] & 1u) == 0) return false;
    uint32_t inv = A066269_N[0];
    for (int i = 0; i < 5; ++i) inv *= 2u - A066269_N[0] * inv;
    A066269_n0inv = (uint32_t)0 - inv;
    static const uint32_t bases[6] = {2, 3, 5, 7, 11, 13};
    for (int i = 0; i < 6; ++i)
        if (!A066269_fermat(bases[i])) return false;
    return true;
}

static idx_t    A066269_found[16];
static int      A066269_nfound = 0;
static int      A066269_m = 0;
static uint32_t A066269_P[A066269_K];
static int      A066269_plen = 0;
static uint32_t A066269_pr[A066269_MLIM + 1];
static bool     A066269_init = false;
static bool     A066269_stop = false;

static void A066269_step(void)
{
    if (!A066269_init) {
        int cnt = 0;
        for (uint32_t c = 2; cnt < A066269_MLIM; ++c) {
            bool ok = true;
            for (int i = 0; i < cnt; ++i) {
                if (A066269_pr[i] * A066269_pr[i] > c) break;
                if (c % A066269_pr[i] == 0) { ok = false; break; }
            }
            if (ok) A066269_pr[cnt++] = c;
        }
        A066269_P[0] = 1;
        A066269_plen = 1;
        A066269_init = true;
    }
    if (A066269_m >= A066269_MLIM) { A066269_stop = true; return; }
    int m = ++A066269_m;
    /* P_m = P_{m-1} * primorial(m) = P_{m-1} * p_1 * ... * p_m */
    for (int j = 0; j < m; ++j) {
        uint64_t c = 0;
        for (int i = 0; i < A066269_plen; ++i) {
            uint64_t s = (uint64_t)A066269_P[i] * A066269_pr[j] + c;
            A066269_P[i] = (uint32_t)s;
            c = s >> 32;
        }
        if (c) {
            if (A066269_plen >= A066269_K - 2) { A066269_stop = true; return; }
            A066269_P[A066269_plen++] = (uint32_t)c;
        }
    }
    /* N = P - 1 */
    for (int i = 0; i < A066269_plen; ++i) A066269_N[i] = A066269_P[i];
    for (int i = 0; i < A066269_plen; ++i) {
        if (A066269_N[i] != 0) { A066269_N[i]--; break; }
        A066269_N[i] = 0xFFFFFFFFu;
    }
    int k = A066269_plen;
    while (k > 1 && A066269_N[k - 1] == 0) --k;
    A066269_k = k;
    if (A066269_probable_prime() && A066269_nfound < 16)
        A066269_found[A066269_nfound++] = (idx_t)m;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    while ((idx_t)A066269_nfound < n && !A066269_stop) A066269_step();
    if (n > (idx_t)A066269_nfound) return 0;
    return (seq_t)A066269_found[n - 1];
}
