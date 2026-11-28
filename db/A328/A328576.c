/*
 * A328576  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => f(i) = f(j), where f(0) = 0 and for n > 0, f(n) = [A276088(n),
 *          A328575(n)], for all i, j.
 * https://oeis.org/A328576
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth transform of f, f(0)=0,
 *            f(n)=[A276088(n), A328575(n)]; computed by scanning n upward and
 *            numbering distinct pairs by first occurrence (hash table)
 * Range:     u8 n <= 822, u16 n <= 32768, u32 n <= 32768, u64 n <= 32768,
 *            u128 n <= 32768, big any n
 * Validated: full, pass, 32769 terms through n = 32768 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static const unsigned pr_a328576[] = {
    2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53, 59, 61, 67, 71, 73, 79, 83, 89, 97
};

static void f_pair_a328576(uint64_t n, uint64_t *x, uint64_t *y)
{
    uint64_t e[32];
    int cnt = 0, i;
    uint64_t r = n;
    while (r > 0 && cnt < 25) {
        uint64_t p = pr_a328576[cnt];
        e[cnt++] = r % p;
        r /= p;
    }
    *x = 0;
    for (i = 0; i < cnt; i++) {
        if (e[i] > 0) {
            *x = e[i];
            e[i]--;
            break;
        }
    }
    uint64_t res = 1;
    for (i = 0; i < cnt; i++) {
        uint64_t j;
        for (j = 1; j < e[i]; j++)
            res *= pr_a328576[i];
    }
    *y = res;
}

static uint32_t *vals_a328576 = NULL;
static uint64_t nvals_a328576 = 0;     /* number of computed terms */
static uint64_t capv_a328576 = 0;

static uint64_t *hx_a328576 = NULL, *hy_a328576 = NULL;
static uint32_t *hid_a328576 = NULL;
static uint64_t hcap_a328576 = 0, hcnt_a328576 = 0;

static uint64_t hash_a328576(uint64_t x, uint64_t y)
{
    uint64_t h = x * 0x9E3779B97F4A7C15ULL ^ (y + 0x7F4A7C15ULL) * 0xC2B2AE3D27D4EB4FULL;
    h ^= h >> 29;
    h *= 0xBF58476D1CE4E5B9ULL;
    h ^= h >> 32;
    return h;
}

static void hgrow_a328576(void)
{
    uint64_t oc = hcap_a328576, i;
    uint64_t *ox = hx_a328576, *oy = hy_a328576;
    uint32_t *oi = hid_a328576;
    hcap_a328576 = oc ? oc * 2 : 1024;
    hx_a328576 = (uint64_t *)calloc(hcap_a328576, sizeof(uint64_t));
    hy_a328576 = (uint64_t *)calloc(hcap_a328576, sizeof(uint64_t));
    hid_a328576 = (uint32_t *)calloc(hcap_a328576, sizeof(uint32_t));
    if (!hx_a328576 || !hy_a328576 || !hid_a328576) abort();
    for (i = 0; i < oc; i++) {
        if (oi[i]) {
            uint64_t k = hash_a328576(ox[i], oy[i]) & (hcap_a328576 - 1);
            while (hid_a328576[k]) k = (k + 1) & (hcap_a328576 - 1);
            hx_a328576[k] = ox[i];
            hy_a328576[k] = oy[i];
            hid_a328576[k] = oi[i];
        }
    }
    free(ox); free(oy); free(oi);
}

seq_t a(idx_t n)
{
    uint64_t target = (uint64_t)n;
    if (nvals_a328576 == 0) {
        capv_a328576 = 1024;
        vals_a328576 = (uint32_t *)malloc(capv_a328576 * sizeof(uint32_t));
        if (!vals_a328576) abort();
        vals_a328576[0] = 1;
        nvals_a328576 = 1;
        hcnt_a328576 = 1;   /* class 1 reserved for f(0) */
        hgrow_a328576();
    }
    while (nvals_a328576 <= target) {
        uint64_t m = nvals_a328576, x, y, k;
        f_pair_a328576(m, &x, &y);
        if ((hcnt_a328576 + 1) * 2 > hcap_a328576) hgrow_a328576();
        k = hash_a328576(x, y) & (hcap_a328576 - 1);
        uint32_t id = 0;
        while (hid_a328576[k]) {
            if (hx_a328576[k] == x && hy_a328576[k] == y) { id = hid_a328576[k]; break; }
            k = (k + 1) & (hcap_a328576 - 1);
        }
        if (!id) {
            hcnt_a328576++;
            id = (uint32_t)hcnt_a328576;
            hx_a328576[k] = x;
            hy_a328576[k] = y;
            hid_a328576[k] = id;
        }
        if (m >= capv_a328576) {
            capv_a328576 *= 2;
            vals_a328576 = (uint32_t *)realloc(vals_a328576, capv_a328576 * sizeof(uint32_t));
            if (!vals_a328576) abort();
        }
        vals_a328576[m] = id;
        nvals_a328576 = m + 1;
    }
    return (seq_t)vals_a328576[target];
}
