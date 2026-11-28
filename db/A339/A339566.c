/*
 * A339566  Primes p such that A007088(p) == 1 (mod p).
 * https://oeis.org/A339566
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = n-th prime p such that A007088(p) == 1 (mod p); found by
 *            a segmented sieve search, testing each prime's binary-as-decimal
 *            residue
 * Range:     u8 n <= 2, u16 n <= 4, u32 n <= 5, u64 n <= 5, u128 n <= 5,
 *            big any n
 * Validated: partial, pass, 5 terms through n = 5 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t A339566_terms[512];
static size_t A339566_count = 0;
static uint64_t A339566_next = 3;           /* next odd start of segment */
static uint64_t A339566_dlo[65536];
static bool A339566_dlo_ready = false;
static uint32_t *A339566_bp = 0;
static size_t A339566_bpn = 0;
static uint64_t A339566_bplim = 0;

static void A339566_build_base(uint64_t lim) {
    if (A339566_bp) free(A339566_bp);
    unsigned char *s = (unsigned char *)calloc(lim + 1, 1);
    size_t cnt = 0;
    for (uint64_t i = 2; i <= lim; i++) {
        if (!s[i]) {
            cnt++;
            for (uint64_t j = i * i; j <= lim; j += i) s[j] = 1;
        }
    }
    A339566_bp = (uint32_t *)malloc((cnt + 1) * sizeof(uint32_t));
    size_t k = 0;
    for (uint64_t i = 2; i <= lim; i++) if (!s[i]) A339566_bp[k++] = (uint32_t)i;
    A339566_bpn = k;
    A339566_bplim = lim;
    free(s);
}

static bool A339566_test(uint64_t p) {
    if ((p >> 32) == 0) {
        uint64_t hi = p >> 16, lo = p & 0xFFFF;
        uint64_t t = 10000000000000000ULL % p;
        uint64_t r = ((A339566_dlo[hi] % p) * t) % p;
        r = (r + A339566_dlo[lo] % p) % p;
        return r == 1;
    } else {
        unsigned __int128 r = 0;
        int b = 63;
        while (b >= 0 && !((p >> b) & 1)) b--;
        for (; b >= 0; b--) {
            r = (r * 10 + ((p >> b) & 1)) % p;
        }
        return r == 1;
    }
}

seq_t a(idx_t n) {
    const uint64_t S = 1u << 17;   /* odd numbers per segment */
    static unsigned char seg[1u << 17];
    if (!A339566_dlo_ready) {
        A339566_dlo[0] = 0;
        for (uint32_t i = 1; i < 65536; i++) {
            A339566_dlo[i] = A339566_dlo[i >> 1] * 10 + (i & 1);
        }
        /* correct: D(i) = D(i>>1)*10 + (i&1) is wrong; D is digit-append, so use proper form */
        for (uint32_t i = 1; i < 65536; i++) {
            uint64_t v = 0, pw = 1;
            uint32_t x = i;
            while (x) { if (x & 1) v += pw; pw *= 10; x >>= 1; }
            A339566_dlo[i] = v;
        }
        A339566_dlo_ready = true;
    }
    while (A339566_count < (size_t)n && A339566_count < 512) {
        uint64_t lo = A339566_next;
        uint64_t hi = lo + 2 * S;
        uint64_t need = 1;
        while (need * need <= hi) need++;
        if (!A339566_bp || A339566_bplim < need) {
            uint64_t l = need * 2;
            if (l < 1024) l = 1024;
            A339566_build_base(l);
        }
        for (uint64_t i = 0; i < S; i++) seg[i] = 0;
        for (size_t k = 1; k < A339566_bpn; k++) {
            uint64_t q = A339566_bp[k];
            if (q * q >= hi) break;
            uint64_t first = ((lo + q - 1) / q) * q;
            if (!(first & 1)) first += q;
            if (first < q * q) first = q * q;
            for (uint64_t j = (first - lo) / 2; j < S; j += q) seg[j] = 1;
        }
        for (uint64_t i = 0; i < S; i++) {
            if (!seg[i]) {
                uint64_t p = lo + 2 * i;
                if (p >= 3 && A339566_test(p)) {
                    if (A339566_count < 512) A339566_terms[A339566_count++] = p;
                }
            }
        }
        A339566_next = hi;
    }
    return (seq_t)A339566_terms[n - 1];
}
