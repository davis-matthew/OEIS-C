/*
 * A077518  a(n) = A077517(n+1)/A077517(n).
 * https://oeis.org/A077518
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, nonn
 * Formula:   a(n) = A077517(n+1)/A077517(n), with A077517(1) = 1 and
 *            A077517(n+1) = smallest multiple of A077517(n) whose decimal
 *            form begins with n+1. Search: for each digit length (shortest
 *            first), the smallest k with k*A077517(n) >= (n+1)*10^t is found
 *            by binary search, and is kept if k*A077517(n) starts w...
 * Range:     u8 n <= 55, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static uint32_t *A077518_P = NULL;    /* A077517(cur), base 1e9 limbs, little endian */
static size_t A077518_Pn = 0, A077518_Pcap = 0;
static uint32_t *A077518_Q = NULL;    /* scratch product */
static size_t A077518_Qn = 0;
static uint64_t *A077518_r = NULL;    /* A077518_r[i] = A077517(i+1)/A077517(i) */
static idx_t A077518_rlen = 0, A077518_rcap = 0;

static const uint64_t A077518_p10[10] = {
    1ULL, 10ULL, 100ULL, 1000ULL, 10000ULL, 100000ULL, 1000000ULL,
    10000000ULL, 100000000ULL, 1000000000ULL };

static size_t A077518_ndig32(uint32_t x)
{
    size_t d = 1;
    while (x >= 10) { x /= 10; ++d; }
    return d;
}

static void A077518_ensure_cap(size_t need)
{
    if (need <= A077518_Pcap) return;
    size_t nc = A077518_Pcap ? A077518_Pcap : 16;
    while (nc < need) nc *= 2;
    A077518_P = (uint32_t *)realloc(A077518_P, nc * sizeof(uint32_t));
    A077518_Q = (uint32_t *)realloc(A077518_Q, nc * sizeof(uint32_t));
    A077518_Pcap = nc;
}

/* Q = P * k  (k <= ~1e9) */
static void A077518_mul(uint64_t k)
{
    A077518_ensure_cap(A077518_Pn + 4);
    uint64_t carry = 0;
    size_t j;
    for (j = 0; j < A077518_Pn; ++j) {
        uint64_t cur = (uint64_t)A077518_P[j] * k + carry;
        A077518_Q[j] = (uint32_t)(cur % 1000000000ULL);
        carry = cur / 1000000000ULL;
    }
    while (carry) {
        A077518_Q[j++] = (uint32_t)(carry % 1000000000ULL);
        carry /= 1000000000ULL;
    }
    A077518_Qn = j;
}

static size_t A077518_qlen(void)
{
    return (A077518_Qn - 1) * 9 + A077518_ndig32(A077518_Q[A077518_Qn - 1]);
}

/* top L decimal digits of Q (Q has len >= L digits) */
static uint64_t A077518_qtop(size_t len, size_t L)
{
    uint64_t v = 0;
    for (size_t pos = len; pos-- > len - L; ) {
        uint32_t limb = A077518_Q[pos / 9];
        v = v * 10 + (limb / (uint32_t)A077518_p10[pos % 9]) % 10;
    }
    return v;
}

/* is P*k >= p*10^t ? */
static bool A077518_ge(uint64_t k, uint64_t p, size_t L, size_t t)
{
    A077518_mul(k);
    size_t len = A077518_qlen();
    if (len != L + t) return len > L + t;
    return A077518_qtop(len, L) >= p;
}

static void A077518_step(uint64_t p)   /* P <- smallest multiple of P starting with p */
{
    size_t L = A077518_ndig32((uint32_t)p);
    size_t D = (A077518_Pn - 1) * 9 + A077518_ndig32(A077518_P[A077518_Pn - 1]);
    size_t t = (D > L) ? D - L : 0;
    for (;; ++t) {
        size_t e = L + t - D + 1;              /* hi = 10^e satisfies ge */
        uint64_t hi = 1;
        for (size_t z = 0; z < e; ++z) hi *= 10;
        uint64_t lo = 1;
        while (lo < hi) {
            uint64_t mid = lo + (hi - lo) / 2;
            if (A077518_ge(mid, p, L, t)) hi = mid; else lo = mid + 1;
        }
        A077518_mul(lo);
        size_t len = A077518_qlen();
        if (len == L + t && A077518_qtop(len, L) == p) {
            for (size_t j = 0; j < A077518_Qn; ++j) A077518_P[j] = A077518_Q[j];
            A077518_Pn = A077518_Qn;
            if (A077518_rlen + 1 >= A077518_rcap) {
                idx_t nc = A077518_rcap ? A077518_rcap * 2 : 64;
                A077518_r = (uint64_t *)realloc(A077518_r, (size_t)nc * sizeof(uint64_t));
                A077518_rcap = nc;
            }
            A077518_r[++A077518_rlen] = lo;
            return;
        }
    }
}

seq_t a(idx_t n)
{
    if (A077518_P == NULL) {
        A077518_ensure_cap(16);
        A077518_P[0] = 1;              /* A077517(1) = 1 */
        A077518_Pn = 1;
        A077518_rlen = 0;
    }
    while (A077518_rlen < n)
        A077518_step((uint64_t)A077518_rlen + 2);   /* prefix for A077517(rlen+2) */
    return (seq_t)A077518_r[n];
}
