/*
 * A317250  Record values in A204911.
 * https://oeis.org/A317250
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = A204911(A317249(n)); computed by search/sieve: scan k
 *            upward, track records of A204911(k)
 * Range:     u8 n <= 22, u16 n <= 28, u32 n <= 28, u64 n <= 28, u128 n <= 28,
 *            big any n
 * Validated: partial, pass, 28 terms through n = 28 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

static uint8_t *R_bits = NULL;
static uint64_t R_lim = 0;

static void R_sieve(uint64_t L)
{
    size_t nb = (size_t)(L / 2 + 1);
    size_t bytes = nb / 8 + 1;
    if (R_bits) free(R_bits);
    R_bits = (uint8_t *)calloc(bytes, 1);
    if (!R_bits) abort();
    R_lim = L;
    R_bits[0] |= 1;
    for (uint64_t i = 3; i * i <= L; i += 2) {
        uint64_t bi = i >> 1;
        if (R_bits[bi >> 3] & (1u << (bi & 7))) continue;
        for (uint64_t j = i * i; j <= L; j += 2 * i) {
            uint64_t bj = j >> 1;
            R_bits[bj >> 3] |= (uint8_t)(1u << (bj & 7));
        }
    }
}

static bool R_isp(uint64_t x)
{
    if (x < 2) return false;
    if (x == 2) return true;
    if (!(x & 1)) return false;
    if (x > R_lim) {
        uint64_t L = R_lim * 2;
        if (L < x + 1024) L = x + 1024;
        R_sieve(L);
    }
    uint64_t b = x >> 1;
    return !(R_bits[b >> 3] & (1u << (b & 7)));
}

static uint64_t R_val_generic(uint64_t k)
{
    for (uint64_t p = 5; ; p++) {
        if (!R_isp(p)) continue;
        uint64_t q = p;
        while (q > k) {
            q -= k;
            if (R_isp(q)) {
                if (q >= 5) return q;
                break;
            }
        }
    }
}

static uint64_t R_val(uint64_t k)
{
    if (k < 2000) return R_val_generic(k);
    uint64_t m = (k & 1) ? 2 * k : k;
    for (uint64_t q = 5; q < m; q += 2) {
        if (!R_isp(q)) continue;
        if (R_isp(q + m)) return q;
    }
    return R_val_generic(k);
}

static uint64_t *R_rec = NULL;
static size_t R_cnt = 0, R_cap = 0;
static uint64_t R_k = 1, R_best = 0;

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if (!R_bits) R_sieve((uint64_t)1 << 20);
    while (R_cnt < (size_t)n) {
        uint64_t v = R_val(R_k);
        if (v > R_best) {
            R_best = v;
            if (R_cnt == R_cap) {
                R_cap = R_cap ? R_cap * 2 : 64;
                R_rec = (uint64_t *)realloc(R_rec, R_cap * sizeof(uint64_t));
                if (!R_rec) abort();
            }
            R_rec[R_cnt++] = v;
        }
        R_k++;
    }
    return (seq_t)R_rec[(size_t)n - 1];
}
