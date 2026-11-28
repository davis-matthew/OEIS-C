/*
 * A086528  Smallest prime which occurs exactly n times in the sequence
 *          A086527.
 * https://oeis.org/A086528
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = smallest prime p occurring exactly n times among the sums
 *            A055265(k)+A055265(k+1) (A086527), found by greedy generation of
 *            A055265 and counting
 * Range:     u8 n <= 8, u16 n <= 30, u32 n <= 39, u64 n <= 39, u128 n <= 39,
 *            big any n
 * Validated: partial, pass, 40 terms through n = 39 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>

static uint64_t *A086528_s = NULL;
static size_t A086528_len = 0, A086528_cap = 0;
static unsigned char *A086528_used = NULL;
static size_t A086528_ucap = 0;
static size_t A086528_minun = 2;

static bool A086528_isprime(uint64_t m)
{
    if (m < 2) return false;
    if (m < 4) return true;
    if (m % 2 == 0) return false;
    for (uint64_t d = 3; d * d <= m; d += 2)
        if (m % d == 0) return false;
    return true;
}

static void A086528_ensure_used(size_t need)
{
    if (need <= A086528_ucap) return;
    size_t nc = A086528_ucap ? A086528_ucap : 256;
    while (nc < need) nc *= 2;
    A086528_used = (unsigned char *)realloc(A086528_used, nc);
    memset(A086528_used + A086528_ucap, 0, nc - A086528_ucap);
    A086528_ucap = nc;
}

static void A086528_extend_to(size_t P)
{
    if (A086528_len == 0) {
        A086528_cap = 256;
        A086528_s = (uint64_t *)malloc(A086528_cap * sizeof(uint64_t));
        A086528_ensure_used(256);
        A086528_s[0] = 1;
        A086528_used[1] = 1;
        A086528_len = 1;
        A086528_minun = 2;
    }
    while (A086528_minun <= P) {
        if (A086528_len + 1 > A086528_cap) {
            A086528_cap *= 2;
            A086528_s = (uint64_t *)realloc(A086528_s, A086528_cap * sizeof(uint64_t));
        }
        uint64_t prev = A086528_s[A086528_len - 1];
        size_t c = A086528_minun;
        for (;;) {
            A086528_ensure_used(c + 1);
            if (!A086528_used[c] && A086528_isprime(prev + (uint64_t)c)) break;
            c++;
        }
        A086528_s[A086528_len++] = (uint64_t)c;
        A086528_used[c] = 1;
        while (A086528_used[A086528_minun]) {
            A086528_minun++;
            A086528_ensure_used(A086528_minun + 1);
        }
    }
}

seq_t a(idx_t n)
{
    size_t P = 1024;
    for (;;) {
        A086528_extend_to(P);
        unsigned int *cnt = (unsigned int *)calloc(P + 1, sizeof(unsigned int));
        for (size_t i = 0; i + 1 < A086528_len; i++) {
            uint64_t sum = A086528_s[i] + A086528_s[i + 1];
            if (sum <= P) cnt[sum]++;
        }
        for (size_t p = 2; p <= P; p++) {
            if ((idx_t)cnt[p] == n && A086528_isprime(p)) {
                free(cnt);
                return (seq_t)p;
            }
        }
        free(cnt);
        P *= 2;
    }
}
