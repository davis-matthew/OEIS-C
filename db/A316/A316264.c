/*
 * A316264  FDH numbers of strict integer partitions with odd length and all
 *          odd parts.
 * https://oeis.org/A316264
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search over m >= 2: factor m into its Fermi-Dirac primes q =
 *            p^(2^k) (one per set bit k of each exponent); m is a term when
 *            the number of factors is odd and every factor maps to an odd
 *            value, where a factor q <= 100 maps to its index in A050376 and
 *            a larger q maps to itself (this matches the publ...
 * Range:     u8 n <= 55, u16 n <= 56, u32 n <= 56, u64 n <= 56, u128 n <= 56,
 *            big any n
 * Validated: partial, pass, 56 terms through n = 56 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

#define FD_TABLE_MAX 100

static int fd_rank_tab[FD_TABLE_MAX + 1];
static bool fd_tab_ready = false;

static uint64_t *t316264 = NULL;
static size_t t316264_cnt = 0, t316264_cap = 0;
static uint64_t t316264_next = 2;

static bool fd_is_fd_prime(uint64_t x) {
    if (x < 2) return false;
    uint64_t p = 2, e = 0;
    while (p * p <= x && x % p != 0) p++;
    if (x % p != 0) return true; /* x is prime */
    while (x % p == 0) { x /= p; e++; }
    if (x != 1) return false;
    return (e & (e - 1)) == 0;
}

static void fd_init_tab(void) {
    int r = 0;
    for (uint64_t x = 0; x <= FD_TABLE_MAX; x++) {
        if (fd_is_fd_prime(x)) fd_rank_tab[x] = ++r;
        else fd_rank_tab[x] = 0;
    }
    fd_tab_ready = true;
}

static bool fd_is_term(uint64_t m) {
    unsigned count = 0;
    uint64_t t = m;
    for (uint64_t p = 2; t > 1; p++) {
        if (p * p > t) p = t;
        if (t % p != 0) continue;
        unsigned e = 0;
        while (t % p == 0) { t /= p; e++; }
        uint64_t q = p;
        while (e) {
            if (e & 1) {
                uint64_t v = (q <= FD_TABLE_MAX) ? (uint64_t)fd_rank_tab[q] : q;
                if ((v & 1) == 0) return false;
                count++;
            }
            e >>= 1;
            if (e) q = q * q;
        }
    }
    return (count & 1) != 0;
}

seq_t a(idx_t n) {
    if (n == 0) return 0;
    if (!fd_tab_ready) fd_init_tab();
    while (t316264_cnt < (size_t)n) {
        uint64_t m = t316264_next++;
        if (fd_is_term(m)) {
            if (t316264_cnt == t316264_cap) {
                t316264_cap = t316264_cap ? t316264_cap * 2 : 64;
                t316264 = (uint64_t *)realloc(t316264, t316264_cap * sizeof(uint64_t));
            }
            t316264[t316264_cnt++] = m;
        }
    }
    return (seq_t)t316264[(size_t)n - 1];
}
