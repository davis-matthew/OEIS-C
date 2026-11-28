/*
 * A273555  a(n) = A001235(n) - floor(A001235(n)^(1/3))^3.
 * https://oeis.org/A273555
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A001235(n) - floor(A001235(n)^(1/3))^3; A001235 by
 *            windowed search for sums of two cubes hit twice
 * Range:     u8 n <= 3, u16 n <= 50, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 50 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static int a1235_cmp(const void *p, const void *q) {
	uint64_t x = *(const uint64_t *)p, y = *(const uint64_t *)q;
	return x < y ? -1 : (x > y ? 1 : 0);
}

#define A1235_HB 20
#define A1235_HSIZE ((size_t)1 << A1235_HB)

static uint64_t *a1235_terms = NULL;
static size_t a1235_nterms = 0, a1235_capterms = 0;
static uint64_t *a1235_ycur = NULL;
static uint64_t a1235_nx = 0, a1235_capx = 0;
static uint64_t a1235_L = 1, a1235_W = 4096;
static uint64_t *a1235_hkey = NULL;
static unsigned char *a1235_hcnt = NULL;
static uint32_t *a1235_used = NULL;

static void a1235_push(uint64_t v) {
	if (a1235_nterms == a1235_capterms) {
		size_t nc = a1235_capterms ? 2 * a1235_capterms : 1024;
		a1235_terms = (uint64_t *)realloc(a1235_terms, nc * sizeof(uint64_t));
		a1235_capterms = nc;
	}
	a1235_terms[a1235_nterms++] = v;
}

static void a1235_window(void) {
	uint64_t L = a1235_L, R = L + a1235_W;
	size_t nused = 0, start = a1235_nterms, i;
	uint64_t mask = A1235_HSIZE - 1, x;
	(void)L;
	for (x = 1;; x++) {
		uint64_t x3 = x * x * x, y;
		if (2 * x3 >= R) break;
		if (x > a1235_nx) {
			if (x >= a1235_capx) {
				uint64_t nc = a1235_capx ? 2 * a1235_capx : 1024;
				a1235_ycur = (uint64_t *)realloc(a1235_ycur, (size_t)nc * sizeof(uint64_t));
				a1235_capx = nc;
			}
			a1235_ycur[x] = x;
			a1235_nx = x;
		}
		y = a1235_ycur[x];
		for (;;) {
			uint64_t v = x3 + y * y * y, h;
			if (v >= R) break;
			h = (v * 0x9E3779B97F4A7C15ULL) >> (64 - A1235_HB);
			while (a1235_hkey[h] != 0 && a1235_hkey[h] != v) h = (h + 1) & mask;
			if (a1235_hkey[h] == 0) {
				a1235_hkey[h] = v;
				a1235_hcnt[h] = 1;
				a1235_used[nused++] = (uint32_t)h;
			} else {
				if (a1235_hcnt[h] == 1) a1235_push(v);
				if (a1235_hcnt[h] < 255) a1235_hcnt[h]++;
			}
			y++;
		}
		a1235_ycur[x] = y;
	}
	for (i = 0; i < nused; i++) a1235_hkey[a1235_used[i]] = 0;
	if (a1235_nterms > start)
		qsort(a1235_terms + start, a1235_nterms - start, sizeof(uint64_t), a1235_cmp);
	a1235_L = R;
	if (nused < ((size_t)1 << 15)) a1235_W *= 2;
	else if (nused > ((size_t)1 << 17) && a1235_W > 1) a1235_W /= 2;
}

static uint64_t A001235_u64(uint64_t n) {
	if (a1235_hkey == NULL) {
		a1235_hkey = (uint64_t *)calloc(A1235_HSIZE, sizeof(uint64_t));
		a1235_hcnt = (unsigned char *)calloc(A1235_HSIZE, 1);
		a1235_used = (uint32_t *)malloc(A1235_HSIZE * sizeof(uint32_t));
	}
	while ((uint64_t)a1235_nterms < n) a1235_window();
	return a1235_terms[n - 1];
}

static uint64_t a273555_icbrt(uint64_t v) {
	uint64_t lo = 0, hi = 2642245; /* floor(cbrt(2^64-1)) */
	while (lo < hi) {
		uint64_t mid = (lo + hi + 1) / 2;
		if (mid * mid * mid <= v) lo = mid;
		else hi = mid - 1;
	}
	return lo;
}

seq_t a(idx_t n) {
	uint64_t v, k;
	if (n < 1) return 0;
	v = A001235_u64((uint64_t)n);
	k = a273555_icbrt(v);
	return (seq_t)(v - k * k * k);
}
