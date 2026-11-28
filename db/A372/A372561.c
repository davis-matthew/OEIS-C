/*
 * A372561  Array read by upward antidiagonals: A(n, k) = A265745(A372560(n,
 *          k)) for n > 1, k >= 1.
 * https://oeis.org/A372561
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = A265745(A(d-i+1, i)) with n = d(d-1)/2 + i, where A(1,k)
 *            = A372443(k-1), A(r,k) = A371094(A(r-1,k)), A371094(x) =
 *            (3x+1)*2^v + (4^v-1)/3 with v = A007814(3x+1). The array values
 *            are held in a private multi-limb integer, so they cannot
 *            overflow. The greedy Jacobsthal count is worked on s =...
 * Range:     u8 n <= 78, u16 n <= 91, u32 n <= 91, u64 n <= 91, u128 n <= 91,
 *            big any n
 * Validated: partial, pass, 91 terms through n = 91 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

#define BIGL_MAX 4096

typedef struct {
    uint32_t L[BIGL_MAX];
    size_t len;
} bigl_t;

static void bigl_norm(bigl_t *b)
{
    while (b->len > 0 && b->L[b->len - 1] == 0) b->len--;
}

static void bigl_set_u64(bigl_t *b, uint64_t v)
{
    b->len = 0;
    while (v) { b->L[b->len++] = (uint32_t)v; v >>= 32; }
}

/* b = 3*b + c */
static void bigl_mul3_add(bigl_t *b, uint32_t c)
{
    uint64_t carry = c;
    for (size_t i = 0; i < b->len; i++) {
        uint64_t v = (uint64_t)b->L[i] * 3u + carry;
        b->L[i] = (uint32_t)v;
        carry = v >> 32;
    }
    if (carry && b->len < BIGL_MAX) b->L[b->len++] = (uint32_t)carry;
}

static size_t bigl_ctz(const bigl_t *b)
{
    size_t i = 0;
    while (i < b->len && b->L[i] == 0) i++;
    if (i >= b->len) return 0;
    uint32_t w = b->L[i];
    size_t c = 0;
    while (!(w & 1u)) { w >>= 1; c++; }
    return i * 32 + c;
}

static void bigl_shl(bigl_t *b, size_t s)
{
    if (b->len == 0 || s == 0) return;
    size_t ws = s / 32, bs = s % 32;
    size_t nlen = b->len + ws + 1;
    if (nlen > BIGL_MAX) nlen = BIGL_MAX;
    for (size_t i = nlen; i-- > 0;) {
        uint32_t v = 0;
        if (i >= ws) {
            size_t j = i - ws;
            uint32_t hi = (j < b->len) ? b->L[j] : 0;
            uint32_t lo = (j >= 1 && j - 1 < b->len) ? b->L[j - 1] : 0;
            v = bs ? ((hi << bs) | (lo >> (32 - bs))) : hi;
        }
        b->L[i] = v;
    }
    b->len = nlen;
    bigl_norm(b);
}

static void bigl_setbit(bigl_t *b, size_t pos)
{
    size_t w = pos / 32;
    if (w >= BIGL_MAX) return;
    while (b->len <= w) b->L[b->len++] = 0;
    b->L[w] |= (uint32_t)1u << (pos % 32);
}

static size_t bigl_topbit(const bigl_t *b)
{
    uint32_t w = b->L[b->len - 1];
    size_t c = 0;
    while (w >>= 1) c++;
    return (b->len - 1) * 32 + c;
}

/* b -= 2^t (requires b >= 2^t) */
static void bigl_sub_pow2(bigl_t *b, size_t t)
{
    size_t i = t / 32;
    uint64_t sub = (uint64_t)1u << (t % 32);
    while (sub && i < b->len) {
        uint64_t cur = b->L[i];
        if (cur >= sub) { b->L[i] = (uint32_t)(cur - sub); sub = 0; }
        else { b->L[i] = (uint32_t)(cur + ((uint64_t)1 << 32) - sub); sub = 1; }
        i++;
    }
    bigl_norm(b);
}

static void bigl_sub1(bigl_t *b) { bigl_sub_pow2(b, 0); }

static void bigl_add1(bigl_t *b)
{
    size_t i = 0;
    while (i < b->len) {
        b->L[i]++;
        if (b->L[i] != 0) return;
        i++;
    }
    if (b->len < BIGL_MAX) b->L[b->len++] = 1;
}

/* true iff b == 2^(t+1) - 1, where t is the top bit */
static int bigl_all_ones(const bigl_t *b, size_t t)
{
    size_t full = (t + 1) / 32, rest = (t + 1) % 32;
    for (size_t i = 0; i < full; i++)
        if (b->L[i] != 0xFFFFFFFFu) return 0;
    if (rest) {
        uint32_t mask = ((uint32_t)1u << rest) - 1u;
        if (b->L[full] != mask) return 0;
    }
    return 1;
}

static uint64_t A372443_h(idx_t j)
{
    uint64_t x = 27;
    for (idx_t s = 0; s < j; s++) {
        x = 3 * x + 1;
        while ((x & 1) == 0) x >>= 1;
    }
    return x;
}

/* x -> A371094(x) */
static void A371094_big(bigl_t *x)
{
    bigl_mul3_add(x, 1);
    size_t v = bigl_ctz(x);
    bigl_shl(x, v);
    for (size_t i = 0; i < v; i++) bigl_setbit(x, 2 * i);
}

/* greedy Jacobsthal count of r, consumes r */
static seq_t A265745_big(bigl_t *r)
{
    seq_t cnt = 0;
    bigl_mul3_add(r, 0); /* s = 3r */
    bigl_norm(r);
    while (r->len > 0) {
        size_t t = bigl_topbit(r);
        if (((t + 1) % 2 == 0) && bigl_all_ones(r, t)) { cnt++; break; }
        if (t % 2 == 1) {
            bigl_sub_pow2(r, t);
            bigl_sub1(r);
        } else {
            bigl_sub_pow2(r, t);
            bigl_add1(r);
        }
        cnt++;
    }
    return cnt;
}

static bigl_t A372561_work;

seq_t a(idx_t n)
{
    idx_t d = 1;
    idx_t rem = n;
    while (rem > d) {
        rem -= d;
        d++;
    }
    idx_t k = rem;
    idx_t row = d - rem + 1;
    bigl_t *x = &A372561_work;
    bigl_set_u64(x, A372443_h(k - 1));
    for (idx_t r = 1; r < row; r++)
        A371094_big(x);
    return A265745_big(x);
}
