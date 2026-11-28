/*
 * A127564  a(n) = product{k=1 to n} A127562(k).
 * https://oeis.org/A127564
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Product_{k=1..n} A127562(k), where A127562 is: b(1)=1,
 *            b(2)=2, and b(n) is the smallest unused positive integer such
 *            that (b(1)+...+b(n)) divides b(1)*...*b(n). Computed by greedy
 *            search tracking prime exponents of the product
 * Range:     u8 n <= 5, u16 n <= 7, u32 n <= 11, u64 n <= 18, u128 n <= 19,
 *            big any n
 * Validated: partial, pass, 19 terms through n = 19 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

#define A127_CAP (1 << 20)

static unsigned char a127_used[A127_CAP];
static int a127_ex[A127_CAP];
static uint64_t a127_terms[A127_CAP];
static size_t a127_cnt = 0;
static uint64_t a127_S = 0;
static uint64_t a127_lo = 3;
static int a127_pr[200];
static int a127_npr = 0;

static int a127_vp(uint64_t a, int p) {
    int k = 0;
    while (a % (uint64_t)p == 0) { a /= (uint64_t)p; k++; }
    return k;
}

static void a127_init(void) {
    int i, j;
    a127_npr = 0;
    for (i = 2; i <= 1024; i++) {
        int isp = 1;
        for (j = 2; j * j <= i; j++) if (i % j == 0) { isp = 0; break; }
        if (isp) a127_pr[a127_npr++] = i;
    }
    a127_terms[1] = 1;
    a127_terms[2] = 2;
    a127_used[1] = 1;
    a127_used[2] = 1;
    a127_ex[2] = 1;
    a127_S = 3;
    a127_cnt = 2;
    a127_lo = 3;
}

/* does (S + a) divide P * a ? */
static int a127_check(uint64_t a) {
    uint64_t m = a127_S + a;
    int i;
    for (i = 0; i < a127_npr; i++) {
        int p = a127_pr[i];
        if (m % (uint64_t)p == 0) {
            int k = 0;
            while (m % (uint64_t)p == 0) { m /= (uint64_t)p; k++; }
            if (k > a127_ex[p] + a127_vp(a, p)) return 0;
        }
    }
    if (m > 1) {
        int have;
        if (m >= A127_CAP) return 0;
        have = a127_ex[m] + ((a % m == 0) ? 1 : 0);
        return have >= 1;
    }
    return 1;
}

static void a127_add_factors(uint64_t a) {
    int i;
    for (i = 0; i < a127_npr; i++) {
        int p = a127_pr[i];
        while (a % (uint64_t)p == 0) { a /= (uint64_t)p; a127_ex[p]++; }
    }
    if (a > 1 && a < A127_CAP) a127_ex[a]++;
}

static void a127_extend(size_t n) {
    if (a127_cnt == 0) a127_init();
    while (a127_cnt < n) {
        uint64_t a;
        while (a127_lo < A127_CAP && a127_used[a127_lo]) a127_lo++;
        for (a = a127_lo; a < A127_CAP; a++) {
            if (!a127_used[a] && a127_check(a)) break;
        }
        if (a >= A127_CAP) return;
        a127_used[a] = 1;
        a127_cnt++;
        a127_terms[a127_cnt] = a;
        a127_add_factors(a);
        a127_S += a;
    }
}

seq_t a(idx_t n) {
    seq_t r = 1;
    size_t k;
    if (n < 1 || n >= (idx_t)A127_CAP) return r;
    a127_extend((size_t)n);
    for (k = 1; k <= (size_t)n && k <= a127_cnt; k++) {
        r *= (seq_t)a127_terms[k];
    }
    return r;
}
