/*
 * A100268  Primes of the form x^4 + y^4 with x^2 + y^2 and x+y also prime.
 * https://oeis.org/A100268
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   not stated
 * Range:     u8 none, u16 n <= 8, u32 n <= 111, u64 n <= 1000, u128 n <= 1000,
 *            big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-22)
 * Helpers:   is_prime_seq, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

/* Search for primes of the form x^4 + y^4 where
   x^2 + y^2 and x + y are also prime. */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include "../utils/is_prime_seq.h"
#include "../utils/mem.h"

/* Compute a^4 in seq_t arithmetic. */
static inline seq_t pow4(uint64_t a)
{
    seq_t t = (seq_t)a * a;   /* a^2 */
    return t * t;             /* (a^2)^2 = a^4 */
}

/* Helper pair (x,y) – only POD, safe for malloc. */
typedef struct { unsigned x; unsigned y; } XY;

/* Return p = x^4 + y^4. */
static inline seq_t node_p(const XY *n)
{
    return pow4(n->x) + pow4(n->y);
}

/* Min‑heap operations on an array of XY. */

static void sift_down(XY *heap, size_t size, size_t i)
{
    size_t smallest = i;
    size_t l = 2 * i + 1;
    size_t r = 2 * i + 2;

    if (l < size && node_p(&heap[l]) < node_p(&heap[smallest]))
        smallest = l;
    if (r < size && node_p(&heap[r]) < node_p(&heap[smallest]))
        smallest = r;

    if (smallest != i) {
        XY tmp = heap[i];
        heap[i] = heap[smallest];
        heap[smallest] = tmp;
        sift_down(heap, size, smallest);
    }
}

static void sift_up(XY *heap, size_t size, size_t i)
{
    while (i > 0) {
        size_t parent = (i - 1) / 2;
        if (node_p(&heap[i]) < node_p(&heap[parent])) {
            XY tmp = heap[i];
            heap[i] = heap[parent];
            heap[parent] = tmp;
            i = parent;
        } else {
            break;
        }
    }
}

/* every term below the completeness bound of the last pass, cached so a
   b-file run does not redo the search for each n */
static seq_t *A100268_found = NULL;
static size_t A100268_nfound = 0;

seq_t a(idx_t n)
{
    if (n == 0)      /* offset is 1; guard anyway */
        return 0;
    if ((size_t)n <= A100268_nfound) return A100268_found[n - 1];

    unsigned B = 256;          /* starting bound for x and y */
    const unsigned MAX_B = 1 << 16;   /* safety limit */

    while (1) {
        /* Allocate a heap of size B (maximum number of active x). */
        XY *heap = (XY *)malloc(sizeof(XY) * B);
        if (!heap)
            return 0;  /* allocation failed */

        /* Initial heap: one entry per x with y = x. */
        size_t heapSize = 0;
        for (unsigned x = 1; x <= B; ++x) {
            heap[heapSize++] = (XY){x, x};
        }

        /* Build min‑heap. */
        for (size_t i = heapSize / 2; i > 0; --i)
            sift_down(heap, heapSize, i - 1);

        idx_t count = 0;        /* found valid primes so far */
        seq_t result = 0;       /* last valid prime */
        size_t cap = 1024;
        seq_t *got = mem_new(seq_t, cap);   /* mem.h: constructs seq_t under big */
        if (!got) { free(heap); return 0; }

        while (heapSize > 0) {
            /* Extract minimum. */
            XY cur = heap[0];
            heap[0] = heap[--heapSize];
            sift_down(heap, heapSize, 0);

            /* Compute current p. */
            seq_t x4 = pow4(cur.x);
            seq_t y4 = pow4(cur.y);
            seq_t p = x4 + y4;

            /* values from 1 + (B+1)^4 on may be missing pairs with y > B
               (the old code went on past it and was wrong from a(370)) */
            if (!(p < (seq_t)1 + pow4((uint64_t)B + 1)))
                break;
/* Test the three primality conditions. */
            if (is_prime_seq(p) &&
                is_prime_seq((seq_t)cur.x * cur.x + (seq_t)cur.y * cur.y) &&
                is_prime_seq((seq_t)(cur.x + cur.y))) {
                if ((size_t)count == cap) {
                    seq_t *g2;
                    cap *= 2;
                    g2 = mem_resize(seq_t, got, cap);
                    if (!g2) { mem_free(got); free(heap); return 0; }
                    got = g2;
                }
                got[count] = p;
                ++count;
                result = p;
            }

            /* Generate next candidate for the same x. */
            unsigned nextY = cur.y + 1;
            if (nextY <= B) {
                heap[heapSize++] = (XY){cur.x, nextY};
                sift_up(heap, heapSize, heapSize - 1);
            }
        }

        free(heap);
        (void)result;
        if ((size_t)count > A100268_nfound) {
            if (A100268_found) mem_free(A100268_found);
            A100268_found = got;
            A100268_nfound = (size_t)count;
        } else {
            mem_free(got);
        }
        if ((size_t)n <= A100268_nfound)          /* enough terms found */
            return A100268_found[n - 1];

        /* Not enough terms: enlarge search range. */
        if (B >= MAX_B)
            return 0;            /* should never happen for required n */

        B *= 4;
    }
}
