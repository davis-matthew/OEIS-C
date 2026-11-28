/*
 * A182140  Numbers n such that A060968(n) = A201629(n).
 * https://oeis.org/A182140
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m with A060968(m) = A201629(m), where A060968 is
 *            multiplicative with a(2)=2, a(2^e)=2^(e+1) (e>1),
 *            a(p^e)=(p-1)p^(e-1) (p=1 mod 4), (p+1)p^(e-1) (p=3 mod 4), and
 *            A201629(m)=m if m even, else the nearest multiple of 4. Computed
 *            by a search
 * Range:     u8 n <= 57, u16 n <= 6555, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>

static uint64_t A060968_f(uint64_t n)
{
    uint64_t res = 1;
    uint64_t p;
    for (p = 2; p * p <= n; ++p) {
        if (n % p == 0) {
            uint64_t e = 0, part;
            while (n % p == 0) { n /= p; ++e; }
            if (p == 2) {
                if (e == 1) part = 2;
                else { part = 1; for (uint64_t j = 0; j < e + 1; ++j) part *= 2; }
            } else {
                uint64_t pp = 1;
                for (uint64_t j = 1; j < e; ++j) pp *= p;
                part = ((p & 3) == 1 ? p - 1 : p + 1) * pp;
            }
            res *= part;
        }
    }
    if (n > 1) {
        if (n == 2) res *= 2;
        else res *= ((n & 3) == 1) ? n - 1 : n + 1;
    }
    return res;
}

static uint64_t A201629_f(uint64_t n)
{
    if ((n & 1) == 0) return n;
    return ((n & 3) == 1) ? n - 1 : n + 1;
}

static uint64_t *_terms = NULL;
static size_t _len = 0, _cap = 0;
static uint64_t _cur = 1;

seq_t a(idx_t n)
{
    while (_len < (size_t)n) {
        if (A060968_f(_cur) == A201629_f(_cur)) {
            if (_len == _cap) {
                _cap = _cap ? _cap * 2 : 256;
                _terms = (uint64_t *)realloc(_terms, _cap * sizeof(uint64_t));
                if (!_terms) abort();
            }
            _terms[_len++] = _cur;
        }
        ++_cur;
    }
    return (seq_t)_terms[(size_t)n - 1];
}
