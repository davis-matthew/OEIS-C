/*
 * A364546  Numbers k such that k is a multiple of A005940(k).
 * https://oeis.org/A364546
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th number k such that A005940(k) divides k. Computed by
 *            search: odd terms o are found by testing each odd k directly,
 *            and the full sequence is {o*2^e}, since k is a term iff 2k is.
 *            Terms with 2^j <= value < 2^(j+1) are the odd terms o < 2^(j+1)
 *            scaled into that range
 * Range:     u8 n <= 21, u16 n <= 51, u32 n <= 58, u64 n <= 58, u128 n <= 58,
 *            big any n
 * Validated: partial, pass, 58 terms through n = 58 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

static uint64_t A364546_primes[72];
static int A364546_np = 0;

static void A364546_init_primes(void) {
    if (A364546_np) return;
    uint64_t c = 2;
    while (A364546_np < 72) {
        bool ok = true;
        for (int i = 0; i < A364546_np; i++) {
            if (A364546_primes[i] * A364546_primes[i] > c) break;
            if (c % A364546_primes[i] == 0) { ok = false; break; }
        }
        if (ok) A364546_primes[A364546_np++] = c;
        c++;
    }
}

/* test whether A005940(k) divides k */
static bool A364546_test(uint64_t k) {
    uint64_t m = k - 1;
    uint64_t res = 1;
    int i = 1;
    while (m > 0) {
        if (m & 1) {
            uint64_t p = A364546_primes[i - 1];
            if (res > k / p) return false;
            res *= p;
            m >>= 1;
        } else {
            m >>= 1;
            i++;
        }
    }
    return (k % res) == 0;
}

static uint64_t A364546_odd[8192];
static size_t A364546_nodd = 0;
static uint64_t A364546_next = 1;

static void A364546_ensure(uint64_t limit) {
    A364546_init_primes();
    while (A364546_next < limit) {
        uint64_t k = A364546_next;
        A364546_next += 2;
        if (A364546_nodd < 8192 && A364546_test(k))
            A364546_odd[A364546_nodd++] = k;
    }
}

static unsigned A364546_fl(uint64_t x) {
    unsigned r = 0;
    while (x > 1) { x >>= 1; r++; }
    return r;
}

static uint64_t A364546_key(uint64_t o) {
    return o << (63 - A364546_fl(o));
}

seq_t a(idx_t n) {
    uint64_t rem = (uint64_t)n;
    for (unsigned j = 0; j < 62; j++) {
        uint64_t lim = (uint64_t)1 << (j + 1);
        A364546_ensure(lim);
        size_t c = 0;
        while (c < A364546_nodd && A364546_odd[c] < lim) c++;
        if (rem > c) { rem -= c; continue; }
        /* sort the odd terms below lim by normalized key (insertion sort) */
        uint64_t buf[8192];
        for (size_t i = 0; i < c; i++) {
            uint64_t o = A364546_odd[i];
            size_t p = i;
            while (p > 0 && A364546_key(buf[p - 1]) > A364546_key(o)) {
                buf[p] = buf[p - 1];
                p--;
            }
            buf[p] = o;
        }
        uint64_t o = buf[rem - 1];
        unsigned e = j - A364546_fl(o);
        seq_t r = (seq_t)o;
        for (unsigned i = 0; i < e; i++) r = r * 2;
        return r;
    }
    return 0;
}
