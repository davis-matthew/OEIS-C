/*
 * A329661  BII-number of the set-system whose MM-number is A329629(n).
 * https://oeis.org/A329661
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search by increasing k for MM-numbers of set-systems: k is
 *            squarefree, and every prime factor p of k has pi(p) > 1
 *            squarefree. For each such k, take s = Sum_{q | pi(p)}
 *            2^(pi(q)-1) for each p | k. Then a(n) = Sum_{p | k} 2^(s-1).
 *            a(1) = 0 (empty set-system, k = 1)
 * Range:     u8 n <= 8, u16 n <= 11, u32 n <= 16, u64 n <= 18, u128 n <= 21,
 *            big any n
 * Validated: partial, pass, 26 terms through n = 26 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint32_t *A329661_spf = 0;
static uint32_t *A329661_pi = 0;
static uint64_t A329661_lim = 0;

static void A329661_sieve(uint64_t L)
{
    if (A329661_spf) { free(A329661_spf); free(A329661_pi); }
    A329661_spf = (uint32_t *)calloc(L + 1, sizeof(uint32_t));
    A329661_pi = (uint32_t *)calloc(L + 1, sizeof(uint32_t));
    A329661_lim = L;
    uint32_t cnt = 0;
    for (uint64_t i = 2; i <= L; i++) {
        if (A329661_spf[i] == 0) {
            A329661_spf[i] = (uint32_t)i;
            cnt++;
            for (uint64_t j = i * i; j <= L; j += i)
                if (A329661_spf[j] == 0) A329661_spf[j] = (uint32_t)i;
        }
        A329661_pi[i] = cnt;
    }
}

static bool A329661_sqfree(uint64_t m)
{
    while (m > 1) {
        uint64_t p = A329661_spf[m];
        m /= p;
        if (m % p == 0) return false;
    }
    return true;
}

/* k is the MM-number of a set-system: squarefree, each part is a nonempty set */
static bool A329661_valid(uint64_t k)
{
    uint64_t x = k;
    while (x > 1) {
        uint64_t p = A329661_spf[x];
        x /= p;
        if (x % p == 0) return false;
        uint64_t m = A329661_pi[p];
        if (m < 2) return false;            /* empty set not allowed */
        if (!A329661_sqfree(m)) return false;
    }
    return true;
}

static seq_t A329661_value(uint64_t k)
{
    seq_t res = 0;
    uint64_t x = k;
    while (x > 1) {
        uint64_t p = A329661_spf[x];
        x /= p;
        uint64_t m = A329661_pi[p];
        uint64_t s = 0;
        uint64_t y = m;
        bool huge = false;
        while (y > 1) {
            uint64_t q = A329661_spf[y];
            y /= q;
            uint64_t e = A329661_pi[q] - 1;
            if (e >= 40) { huge = true; break; }
            s += (uint64_t)1 << e;
        }
        if (huge || s == 0) continue;       /* not representable in any case */
        uint64_t e = s - 1;
        if (e > ((uint64_t)1 << 24)) continue;
        seq_t p2 = 1;
        for (uint64_t i = 0; i < e; i++) p2 *= 2;
        res += p2;
    }
    return res;
}

seq_t a(idx_t n)
{
    static uint64_t cn = 0, ck = 0;
    if (!A329661_spf) A329661_sieve((uint64_t)1 << 16);
    if (n < cn || cn == 0) { cn = 0; ck = 0; }
    while (cn < n) {
        ck++;
        if (ck > A329661_lim) A329661_sieve(A329661_lim * 2);
        if (ck == 1 || A329661_valid(ck)) cn++;
    }
    if (ck == 1) return 0;
    return A329661_value(ck);
}
