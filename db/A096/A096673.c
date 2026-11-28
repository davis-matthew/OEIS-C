/*
 * A096673  Largest side of the first primitive d-arithmetic triangle, where
 *          d=A072330(n).
 * https://oeis.org/A096673
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   d = A072330(n); a(n) = 2c+d for the least c > d with (c^2-d^2)/3
 *            a perfect square and gcd(d,2c)=1 (search)
 * Range:     u8 n <= 5, u16 n <= 25, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 50 (2026-11-21)
 * Helpers:   gcd, is_square, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"
#include "../utils/is_square.h"
#include "../utils/gcd.h"

static idx_t A072330_spf_limit = 0;
static idx_t *A072330_spf = NULL;
static seq_t *A072330_seq = NULL;
static size_t A072330_len = 0;
static size_t A072330_cap = 0;
static idx_t A072330_last = 1;

static void A072330_ensure_spf(idx_t limit)
{
    if (limit <= A072330_spf_limit) return;
    idx_t nl = (A072330_spf_limit == 0) ? 16384 : A072330_spf_limit;
    while (nl < limit) nl <<= 1;
    idx_t *ns = (idx_t *)calloc(nl + 1, sizeof(idx_t));
    if (!ns) exit(1);
    for (idx_t i = 2; i * i <= nl; ++i) {
        if (!ns[i]) {
            ns[i] = i;
            for (idx_t j = i * i; j <= nl; j += i)
                if (!ns[j]) ns[j] = i;
        }
    }
    for (idx_t i = 2; i <= nl; ++i)
        if (!ns[i]) ns[i] = i;
    free(A072330_spf);
    A072330_spf = ns;
    A072330_spf_limit = nl;
}

static bool A072330_is_allowed(idx_t x)
{
    while (x > 1) {
        idx_t p = A072330_spf[x];
        idx_t r = p % 12;
        if (!(r == 1 || r == 11)) return false;
        do { x /= p; } while (x % p == 0);
    }
    return true;
}

static idx_t A072330_a(idx_t n)
{
    if (!A072330_seq) {
        A072330_ensure_spf(16384);
        A072330_cap = 16;
        A072330_seq = mem_new(seq_t, A072330_cap);
        if (!A072330_seq) exit(1);
        A072330_seq[0] = (seq_t)1;
        A072330_len = 1;
    }
    while (A072330_len < n) {
        ++A072330_last;
        A072330_ensure_spf(A072330_last);
        if (A072330_is_allowed(A072330_last)) {
            if (A072330_len + 1 > A072330_cap) {
                A072330_cap *= 2;
                A072330_seq = mem_resize(seq_t, A072330_seq, A072330_cap);
                if (!A072330_seq) exit(1);
            }
            A072330_seq[A072330_len++] = (seq_t)A072330_last;
        }
    }
    return (idx_t)A072330_seq[n - 1];
}

seq_t a(idx_t n)
{
    seq_t d = (seq_t)A072330_a(n);
    seq_t d2 = d * d;
    for (seq_t c = d + 1;; ++c) {
        seq_t t = c * c - d2;
        if (t % 3 != 0) continue;
        t /= 3;
        if (!is_square(t)) continue;
        if (gcd(d, c) != 1) continue;
        if (c % 2 == 0 && d % 2 == 0) continue;
        return 2 * c + d;
    }
}
