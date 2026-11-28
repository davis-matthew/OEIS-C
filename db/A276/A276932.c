/*
 * A276932  Row 2 of A276953: a(n) = A153880(A273670(n)).
 * https://oeis.org/A276932
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A153880(A273670(n)); A273670 found by incremental search
 *            (a(0)=1, next number > previous with a maximal factorial-base
 *            digit), A153880 shifts factorial-base digits left one place
 * Range:     u8 n <= 39, u16 n <= 7323, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static bool A273670_has_max(seq_t x)
{
    seq_t n = x;
    seq_t k = 1;
    while (n > 0) {
        seq_t mod = k + 1;
        seq_t d = n % mod;
        if (d == k) return true;
        n = n / mod;
        k = k + 1;
    }
    return false;
}

static seq_t *A273670_cache = NULL;
static idx_t A273670_csz = 0;
static idx_t A273670_cap = 0;

static void A273670_grow(idx_t need)
{
    if (need <= A273670_cap) return;
    idx_t newcap = A273670_cap ? A273670_cap * 2 : 32;
    while (newcap < need) newcap *= 2;
    seq_t *p = mem_resize(seq_t, A273670_cache, (size_t)newcap);
    if (!p) abort();
    A273670_cache = p;
    A273670_cap = newcap;
}

static seq_t A273670_a(idx_t n)
{
    if (!A273670_cache) {
        A273670_grow(32);
        A273670_cache[0] = (seq_t)1;
        A273670_csz = 1;
    }
    while (A273670_csz <= n) {
        seq_t cand = A273670_cache[A273670_csz - 1] + 1;
        while (!A273670_has_max(cand)) cand = cand + 1;
        A273670_grow(A273670_csz + 1);
        A273670_cache[A273670_csz] = cand;
        A273670_csz++;
    }
    return A273670_cache[n];
}

static seq_t A153880_a(seq_t n)
{
    seq_t result = 0;
    seq_t fac = 2;
    seq_t i = 1;
    while (n > 0) {
        seq_t d = n % (i + 1);
        result += d * fac;
        n = (n - d) / (i + 1);
        fac *= (i + 2);
        ++i;
    }
    return result;
}

seq_t a(idx_t n)
{
    return A153880_a(A273670_a(n));
}
