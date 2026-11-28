/*
 * A182976  Denominators of fractions with the same position in
 *          A020652/A038567 and A182972/A182973.
 * https://oeis.org/A182976
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, frac, more
 * Formula:   a(n) = denominator of the n-th fraction p/q (p<q, gcd=1) whose
 *            position in A020652/A038567 (by denominator q, then p) equals
 *            its position in A182972/A182973 (by sum p+q, then p). Computed
 *            by a search over q with totient prefix sums T(m), pos_A =
 *            T(q-1)-1+#{p'<=p: gcd(p',q)=1}, pos_B = (T(p+q-1)-2...
 * Range:     u8 n <= 8, u16 n <= 16, u32 n <= 19, u64 n <= 19, u128 n <= 19,
 *            big any n
 * Validated: partial, pass, 19 terms through n = 19 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint32_t *m_spf = NULL;
static uint64_t *m_T = NULL;
static uint64_t m_lim = 0;

static void m_build(uint64_t lim)
{
    uint64_t i, j;
    uint32_t *spf = (uint32_t *)malloc((size_t)(lim + 1) * sizeof(uint32_t));
    uint32_t *phi = (uint32_t *)malloc((size_t)(lim + 1) * sizeof(uint32_t));
    uint64_t *T = (uint64_t *)malloc((size_t)(lim + 1) * sizeof(uint64_t));
    if (!spf || !phi || !T) abort();
    for (i = 0; i <= lim; i++) spf[i] = 0;
    for (i = 2; i <= lim; i++) {
        if (spf[i] == 0) {
            for (j = i; j <= lim; j += i)
                if (spf[j] == 0) spf[j] = (uint32_t)i;
        }
    }
    phi[0] = 0;
    T[0] = 0;
    if (lim >= 1) { phi[1] = 1; T[1] = 1; }
    for (i = 2; i <= lim; i++) {
        uint32_t p = spf[i];
        uint64_t mm = i / p;
        if (mm % p == 0) phi[i] = phi[mm] * p;
        else phi[i] = phi[mm] * (p - 1);
        T[i] = T[i - 1] + phi[i];
    }
    free(phi);
    free(m_spf);
    free(m_T);
    m_spf = spf;
    m_T = T;
    m_lim = lim;
}

/* number of integers in [1,x] coprime to m */
static uint64_t m_cnt(uint64_t x, uint64_t m)
{
    uint64_t pr[16];
    int k = 0, i;
    uint32_t mask;
    int64_t total = 0;
    while (m > 1) {
        uint64_t p = m_spf[m];
        pr[k++] = p;
        while (m % p == 0) m /= p;
    }
    for (mask = 0; mask < (1u << k); mask++) {
        uint64_t d = 1;
        int bits = 0;
        for (i = 0; i < k; i++)
            if (mask & (1u << i)) { d *= pr[i]; bits++; }
        if (bits & 1) total -= (int64_t)(x / d);
        else total += (int64_t)(x / d);
    }
    return (uint64_t)total;
}

static uint64_t gcd_m(uint64_t a, uint64_t b)
{
    while (b) { uint64_t t = a % b; a = b; b = t; }
    return a;
}

static uint64_t *m_res = NULL;
static size_t m_cntres = 0, m_cap = 0;
static uint64_t m_q = 1;     /* last processed q */
static uint64_t m_sptr = 3;

seq_t a(idx_t n)
{
    while (m_cntres < (size_t)n) {
        uint64_t q = m_q + 1;
        uint64_t aLo, aHi, s;
        if (m_lim < 2 * q + 16) {
            uint64_t nl = m_lim ? m_lim : (1u << 20);
            while (nl < 2 * q + 16) nl *= 2;
            if (nl < 2 * m_lim) nl = 2 * m_lim;
            m_build(nl);
        }
        aLo = m_T[q - 1];
        aHi = m_T[q] - 1;
        /* advance pointer: first s whose B block ends at or after aLo */
        while ((m_T[m_sptr] - 2) / 2 < aLo) m_sptr++;
        for (s = m_sptr; ; s++) {
            uint64_t bLo = (m_T[s - 1] - 2) / 2 + 1;
            uint64_t p;
            if (bLo > aHi) break;
            if (s <= q) continue;
            p = s - q;
            if (p >= q) break;
            if (gcd_m(p, q) != 1) continue;
            {
                uint64_t posA = m_T[q - 1] - 1 + m_cnt(p, q);
                uint64_t posB = (m_T[s - 1] - 2) / 2 + m_cnt(p, s);
                if (posA == posB) {
                    if (m_cntres == m_cap) {
                        m_cap = m_cap ? m_cap * 2 : 64;
                        m_res = (uint64_t *)realloc(m_res, m_cap * sizeof(uint64_t));
                        if (!m_res) abort();
                    }
                    m_res[m_cntres++] = q;
                }
            }
        }
        m_q = q;
    }
    return (seq_t)m_res[(size_t)n - 1];
}
