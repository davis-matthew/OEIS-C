/*
 * A179912  Primes with four embedded primes.
 * https://oeis.org/A179912
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, nonn
 * Formula:   a(n) = n-th prime p such that A079066(p) = 4, i.e. exactly 4
 *            distinct primes (other than p) occur as substrings of p; found
 *            by search
 * Range:     u8 n <= 2, u16 n <= 43, u32 n <= 43, u64 n <= 43, u128 n <= 43,
 *            big any n
 * Validated: partial, pass, 43 terms through n = 43 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static bool A179912_isp(uint64_t n)
{
    if (n < 2) return false;
    if (n % 2 == 0) return n == 2;
    for (uint64_t d = 3; d * d <= n; d += 2)
        if (n % d == 0) return false;
    return true;
}

static int A179912_mem(uint64_t p)
{
    char buf[24];
    int len = 0;
    uint64_t t = p;
    while (t) { buf[len++] = (char)('0' + t % 10); t /= 10; }
    for (int i = 0; i < len / 2; ++i) {
        char c = buf[i]; buf[i] = buf[len - 1 - i]; buf[len - 1 - i] = c;
    }
    uint64_t seen[256];
    int cnt = 0;
    for (int s = 0; s < len; ++s) {
        uint64_t v = 0;
        for (int e = s; e < len; ++e) {
            v = v * 10 + (uint64_t)(buf[e] - '0');
            if (v >= p) break;
            if (v < 2) continue;
            if (!A179912_isp(v)) continue;
            bool dup = false;
            for (int k = 0; k < cnt; ++k)
                if (seen[k] == v) { dup = true; break; }
            if (!dup && cnt < 256) seen[cnt++] = v;
        }
    }
    return cnt;
}

static uint64_t *A179912_terms = NULL;
static size_t A179912_cnt = 0, A179912_cap = 0;
static uint64_t A179912_next = 2;

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    while (A179912_cnt < (size_t)n) {
        uint64_t c = A179912_next++;
        if (!A179912_isp(c)) continue;
        if (A179912_mem(c) != 4) continue;
        if (A179912_cnt == A179912_cap) {
            size_t nc = A179912_cap ? A179912_cap * 2 : 128;
            uint64_t *tmp = (uint64_t *)realloc(A179912_terms, nc * sizeof(uint64_t));
            if (!tmp) exit(1);
            A179912_terms = tmp;
            A179912_cap = nc;
        }
        A179912_terms[A179912_cnt++] = c;
    }
    return (seq_t)A179912_terms[(size_t)n - 1];
}
