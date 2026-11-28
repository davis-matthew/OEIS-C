/*
 * A133956  Complement of A133957.
 * https://oeis.org/A133956
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th prime p that is NOT a concatenation of two or more
 *            primes in nondecreasing order (complement of A133957 within the
 *            primes); found by search
 * Range:     u8 n <= 46, u16 n <= 58, u32 n <= 58, u64 n <= 58, u128 n <= 58,
 *            big any n
 * Validated: partial, pass, 58 terms through n = 58 (2026-11-21)
 * Helpers:   is_prime_seq, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_prime_seq.h"
#include "../utils/mem.h"

static void A133956_to_str(seq_t v, char *buf, size_t *len)
{
    char tmp[64];
    int pos = 0;
    if (v == 0) { buf[0] = '0'; *len = 1; return; }
    while (v != 0) {
        tmp[pos++] = (char)('0' + (int)(v % 10));
        v /= 10;
    }
    for (int i = 0; i < pos; ++i) buf[i] = tmp[pos - 1 - i];
    *len = (size_t)pos;
}

static bool A133956_split(const char *s, size_t pos, size_t len, seq_t prev, int parts)
{
    if (pos == len) return parts >= 2;
    if (s[pos] == '0') return false;
    seq_t val = 0;
    for (size_t j = pos; j < len; ++j) {
        val = val * 10 + (seq_t)(s[j] - '0');
        if ((parts == 0 || val >= prev) && is_prime_seq(val)) {
            if (A133956_split(s, j + 1, len, val, parts + 1)) return true;
        }
    }
    return false;
}

seq_t a(idx_t n)
{
    static seq_t *tab = NULL;
    static size_t cnt = 0, cap = 0;
    static seq_t cand = 1;

    if (n < 1) return 0;
    if (!tab) {
        cap = 64;
        tab = mem_new(seq_t, cap);
        if (!tab) return 0;
    }
    while ((idx_t)cnt < n) {
        if (cand == 1) cand = 2; else if (cand == 2) cand = 3; else cand += 2;
        if (is_prime_seq(cand)) {
            char buf[64];
            size_t len;
            A133956_to_str(cand, buf, &len);
            if (!A133956_split(buf, 0, len, 0, 0)) {
                if (cnt == cap) {
                    cap *= 2;
                    seq_t *t = mem_resize(seq_t, tab, cap);
                    if (!t) return 0;
                    tab = t;
                }
                tab[cnt++] = cand;
            }
        }
    }
    return tab[n - 1];
}
