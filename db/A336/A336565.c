/*
 * A336565  Numbers k for which (A057723(k)-k) is equal to gcd(k-A308135(k),
 *          A057723(k)-k).
 * https://oeis.org/A336565
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = n-th k with A057723(k)-k = gcd(k-A308135(k),
 *            A057723(k)-k); found by a segmented sieve over k (non-squarefree
 *            k, plus k=6) and cached
 * Range:     u8 n <= 3, u16 n <= 11, u32 n <= 14, u64 n <= 14, u128 n <= 14,
 *            big any n
 * Validated: partial, pass, 14 terms through n = 14 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

#define A336565_SEG 32768u
#define A336565_PL  (1u << 17)

static uint64_t A336565_sig[A336565_SEG];
static uint64_t A336565_core[A336565_SEG];
static uint64_t A336565_prod[A336565_SEG];
static unsigned char A336565_flag[A336565_SEG];

static uint32_t A336565_pr[16000];
static size_t A336565_np = 0;
static int A336565_init = 0;

static uint64_t A336565_terms[256];
static size_t A336565_cnt = 0;
static uint64_t A336565_next = 1;

static void A336565_setup(void)
{
    static unsigned char comp[A336565_PL + 1];
    uint32_t i, j;
    for (i = 2; i <= A336565_PL; i++) {
        if (!comp[i]) {
            if (A336565_np < 16000) A336565_pr[A336565_np++] = i;
            for (j = i * 2; j <= A336565_PL; j += i) comp[j] = 1;
        }
    }
    A336565_init = 1;
}

static void A336565_segment(uint64_t lo)
{
    uint64_t hi = lo + A336565_SEG;
    uint32_t i;
    size_t t;
    for (i = 0; i < A336565_SEG; i++) {
        A336565_sig[i] = 1;
        A336565_core[i] = 1;
        A336565_prod[i] = 1;
        A336565_flag[i] = 0;
    }
    for (t = 0; t < A336565_np; t++) {
        uint64_t p = A336565_pr[t];
        uint64_t m, pw, sa_prev, cb_prev, sa, cb;
        if (p * p >= hi) break;
        for (m = ((lo + p - 1) / p) * p; m < hi; m += p) {
            uint64_t k = m - lo;
            A336565_sig[k] *= p + 1;
            A336565_core[k] *= p;
            A336565_prod[k] *= p;
        }
        sa_prev = 1 + p;
        cb_prev = p;
        pw = p * p;
        while (pw < hi) {
            sa = sa_prev + pw;
            cb = cb_prev + pw;
            for (m = ((lo + pw - 1) / pw) * pw; m < hi; m += pw) {
                uint64_t k = m - lo;
                A336565_sig[k] = A336565_sig[k] / sa_prev * sa;
                A336565_core[k] = A336565_core[k] / cb_prev * cb;
                A336565_prod[k] *= p;
                A336565_flag[k] = 1;
            }
            sa_prev = sa;
            cb_prev = cb;
            pw *= p;
        }
    }
    for (i = 0; i < A336565_SEG; i++) {
        uint64_t m = lo + i;
        uint64_t q, sg, cr, d1, S, d2;
        int ok;
        if (m == 1) continue;
        if (!A336565_flag[i] && m != 6) continue;
        q = m / A336565_prod[i];
        sg = A336565_sig[i];
        cr = A336565_core[i];
        if (q > 1) { sg *= q + 1; cr *= q; }
        d1 = cr - m;
        S = sg - cr;
        d2 = (m >= S) ? (m - S) : (S - m);
        if (d1 == 0) ok = (d2 == 0);
        else ok = (d2 % d1 == 0);
        if (ok && A336565_cnt < 256) A336565_terms[A336565_cnt++] = m;
    }
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    if (!A336565_init) A336565_setup();
    while (A336565_cnt < (size_t)n) {
        if (A336565_next > 17000000000ULL) return (seq_t)0;
        A336565_segment(A336565_next);
        A336565_next += A336565_SEG;
    }
    return (seq_t)A336565_terms[n - 1];
}
