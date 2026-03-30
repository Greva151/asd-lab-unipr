#include <fstream>
#include <iostream>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
using namespace std;

#define READ(arr, i) (ct_read++, arr[i])

int ct_swap = 0;
int ct_cmp  = 0;
int ct_read = 0;

int max_dim = 0;
int ntests  = 100;
int ndiv    = 1;
int details = 0;
int graph   = 0;
int MIN     = 0;
int n       = 0;  // dimensione dell'array

// ─────────────────────────────────────────────
//  Utilità
// ─────────────────────────────────────────────
void print_array(int *A, int dim) {
    for (int j = 0; j < dim; j++)
        printf("%d ", A[j]);
    printf("\n");
}

void swap(int &a, int &b) {
    int tmp = a;
    a = b;
    b = tmp;
    ct_swap++;
}

int parse_cmd(int argc, char **argv) {
    max_dim = 1000;

    for (int i = 1; i < argc; i++) {
        if (argv[i][1] == 'd')  ndiv    = atoi(argv[i] + 3);
        if (argv[i][1] == 't')  ntests  = atoi(argv[i] + 3);
        if (argv[i][1] == 'v')  details = 1;
        if (argv[i][1] == 'g') { graph = 1; ndiv = 1; ntests = 1; }
    }
    return 0;
}

// ─────────────────────────────────────────────
//  Merge (2-way, usato dal merge sort classico)
// ─────────────────────────────────────────────
void merge(int arr[], int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    int *L = new int[n1];
    int *R = new int[n2];

    for (int i = 0; i < n1; i++) L[i] = READ(arr, left + i);
    for (int j = 0; j < n2; j++) R[j] = READ(arr, mid + 1 + j);

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) arr[k++] = L[i++];
        else               arr[k++] = R[j++];
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];

    delete[] L;
    delete[] R;
}

void cycleSort (int arr[], int n)
{
    // count number of memory writes
    int writes = 0;

    // traverse array elements and put it to on
    // the right place
    for (int cycle_start=0; cycle_start<=n-2; cycle_start++)
    {
        // initialize item as starting point
        int item = arr[cycle_start];
        ct_read++; 

        // Find position where we put the item. We basically
        // count all smaller elements on right side of item.
        int pos = cycle_start;
        for (int i = cycle_start+1; i<n; i++) {
            if (arr[i] < item)
                pos++;
            ct_read++;
        }

        // If item is already in correct position
        if (pos == cycle_start)
            continue;

        // ignore all duplicate  elements
        while (item == arr[pos]) {
            pos += 1;
            ct_read++; 
        }
        ct_read++; 

        // put the item to it\'s right position
        if (pos != cycle_start)
        {
            swap(item, arr[pos]);
            writes++;
        }

        // Rotate rest of the cycle
        while (pos != cycle_start)
        {
            pos = cycle_start;

            // Find position where we put the element
            for (int i = cycle_start+1; i<n; i++) {
                if (arr[i] < item)
                    pos += 1;
                ct_read++;
            }

            // ignore all duplicate  elements
            while (item == arr[pos]) {
                pos += 1;
                ct_read++; 
            }
            ct_read++; 

            // put the item to it\'s right position
            if (item != arr[pos])
            {
                ct_read++; 
                swap(item, arr[pos]);
                writes++;
            }
        }
    }

    // Number of memory writes or swaps
    // cout << writes << endl ;
}

// ─────────────────────────────────────────────
//  Radix Sort MSD base-2
// ─────────────────────────────────────────────
void radix_sort_DnC(int a[], int level, int l, int r) {
    if (l == r || level < 0) return;
    int left = l, right = r;
    while (left <= right) {
        while (!(a[left] >> level & 1)) { ++left;  ct_read++; }
        ct_read++;
        while (a[right] >> level & 1)  { --right; ct_read++; }
        if (left <= right) {
            swap(a[left], a[right]);
            ct_read += 2;
            ++left; --right;
        }
    }
    if (left  < r) radix_sort_DnC(a, level - 1, left,  r);
    if (l < right) radix_sort_DnC(a, level - 1, l, right);
}

/**
 * Radix Sort (MSD, Base 2)
 * Average / Best / Worst: O(n log k)   Space: O(log k)   Not Stable
 */
void radix_sort(int a[], int n) {
    int level = 0;
    while ((1 << level) < n) ++level;
    radix_sort_DnC(a, level, 0, n - 1);
}

// ─────────────────────────────────────────────
//  Shell Sort (sequenza Ciura 2001)
// ─────────────────────────────────────────────
int gaps[] = {1750, 701, 301, 132, 57, 23, 10, 4, 1};

/**
 * Shell Sort Optimized (gaps Ciura 2001)
 * Best: O(n)   Worst: unknown   Space: O(1)   Not Stable
 */
void shell_sort(int a[], int n) {
    for (int gap : gaps) {
        ct_read++;                          // lettura elemento di gaps[]
        for (int i = gap; i < n; ++i) {
            int cur = a[i];
            ct_read++;                      // lettura a[i]
            int j = i;
            for (; j >= gap && a[j - gap] > cur; j -= gap) {
                a[j] = a[j - gap];
                ct_read += 2;               // lettura a[j-gap] (confronto + assegnazione)
            }
            ct_read++;                      // ultima lettura a[j-gap] che ha terminato il loop
            a[j] = cur;
        }
    }
}

// ─────────────────────────────────────────────
//  K-way Merge — min-heap su array statico
// ─────────────────────────────────────────────
#define MAX_BLOCKS 64

struct Node {
    int value;      // valore corrente
    int block_idx;  // blocco di provenienza
    int elem_idx;   // posizione assoluta nell'array sorgente
};

static void swap_nodes(Node *a, Node *b) {
    Node tmp = *a; *a = *b; *b = tmp;
}

// risali verso la radice
static void heap_sift_up(Node *heap, int idx) {
    while (idx > 0) {
        int parent = (idx - 1) / 2;
        if (heap[parent].value > heap[idx].value) {
            swap_nodes(&heap[parent], &heap[idx]);
            idx = parent;
        } else break;
    }
}

// scendi verso le foglie
static void heap_sift_down(Node *heap, int size, int idx) {
    while (true) {
        int left    = 2 * idx + 1;
        int right   = 2 * idx + 2;
        int smallest = idx;
        if (left  < size && heap[left].value  < heap[smallest].value) smallest = left;
        if (right < size && heap[right].value < heap[smallest].value) smallest = right;
        if (smallest == idx) break;
        swap_nodes(&heap[idx], &heap[smallest]);
        idx = smallest;
        ct_read += 2; 
    }
}

static void heap_push(Node *heap, int *size, Node node) {
    ct_read++; 
    heap[(*size)++] = node;
    heap_sift_up(heap, *size - 1);
}

static Node heap_pop(Node *heap, int *size) {
    ct_read += 2; 
    Node min = heap[0];
    heap[0]  = heap[--(*size)];
    heap_sift_down(heap, *size, 0);
    return min;
}

/**
 * K-way Merge
 *
 * Fonde k blocchi già ordinati (contigui in arr) in out[].
 * Ogni elemento di arr viene letto esattamente una volta → n letture totali.
 *
 * Parametri:
 *   arr        → array sorgente flat (i blocchi sono contigui)
 *   n          → numero totale di elementi
 *   block_size → dimensione di ogni blocco (l'ultimo può essere più corto)
 *   out        → buffer di output (dimensione >= n, già allocato)
 */
void kway_merge(int *arr, int n, int block_size, int *out) {
    // numero di blocchi (arrotondato per eccesso)
    int k = (n + block_size - 1) / block_size;

    // inizio e fine (esclusa) di ogni blocco
    int block_start[MAX_BLOCKS];
    int block_end  [MAX_BLOCKS];
    for (int b = 0; b < k; b++) {
        block_start[b] = b * block_size;
        block_end  [b] = block_start[b] + block_size;
        ct_read += 3; 
        if (block_end[b] > n) {
            block_end[b] = n;   // ultimo blocco più corto
            ct_read += 2; 
        }
        ct_read++; 
    }

    Node heap[MAX_BLOCKS];
    int  heap_size = 0;

    // inizializza l'heap con il primo elemento di ogni blocco → k letture
    for (int b = 0; b < k; b++) {
        if (block_start[b] < block_end[b]) {
            Node nd;
            nd.value     = READ(arr, block_start[b]);  // ← lettura tracciata
            nd.block_idx = b;
            nd.elem_idx  = block_start[b];
            ct_read += 3; 
            heap_push(heap, &heap_size, nd);
        }
        ct_read += 2; 
    }

    // merge: ogni iterazione legge al più 1 elemento → n letture totali
    int out_idx = 0;
    while (heap_size > 0) {
        Node cur        = heap_pop(heap, &heap_size);
        out[out_idx++]  = cur.value;
        ct_read++; 
        int next = cur.elem_idx + 1;
        if (next < block_end[cur.block_idx]) {
            Node nd;
            nd.value     = READ(arr, next);            // ← lettura tracciata
            nd.block_idx = cur.block_idx;
            nd.elem_idx  = next;
            heap_push(heap, &heap_size, nd);
            ct_read++; 
        }
        ct_read++; 
    }
}

// ─────────────────────────────────────────────
//  Main
// ─────────────────────────────────────────────
int main(int argc, char **argv) {
    int i, test;
    int *A;

    if (parse_cmd(argc, argv))
        return 1;

    A = new int[max_dim];
    int *out = new int[max_dim];   // buffer per k-way merge

    n = max_dim;

    ifstream input_data;
    input_data.open("data.csv");

    int  read_min = -1;
    int  read_max = -1;
    long read_avg = 0;

    for (test = 0; test < ntests; test++) {

        // caricamento array da CSV
        for (i = 0; i < n; i++) {
            char comma;
            input_data >> A[i];
            if (A[i] < MIN) MIN = A[i];
            input_data >> comma;
        }

        if (details) {
            printf("caricato array di dimensione %d\n", n);
            print_array(A, n);
        }

        ct_swap = 0;
        ct_cmp  = 0;
        ct_read = 0;

        // ── FASE 1: Shell Sort su ogni blocco di 30 elementi ──────────────
        //    (corretto da n/2 a n: tutti i blocchi vengono ordinati)
        // int block_size = 30;
        // for (i = 0; i < n / 2; i += block_size) {
        //     int blen = block_size;
        //     if (i + blen > n) blen = n - i;   // ultimo blocco più corto
        //     cycleSort(A + i, blen);
        // }

        // // ── FASE 2: K-way Merge dei blocchi ordinati ──────────────────────
        // //    Ogni elemento viene letto esattamente una volta → n letture
        // kway_merge(A, n, block_size, out);

        // copia il risultato ordinato in A
        // for (i = 0; i < n; i++)
            // A[i] = out[i];
            //
            //

        for(int i = 0; i < n; i++)
            A[i] += MIN; 
        
        for(int i = 0; i < n; i += 40) {
            radix_sort(A + i, 40); 
        }

        for(int i = 0; i < n; i++)
            A[i] -= MIN;

        if (details) {
            printf("Output:\n");
            print_array(A, n);
        }

        // statistiche
        read_avg += ct_read;
        if (read_min < 0 || read_min > ct_read) read_min = ct_read;
        if (read_max < 0 || read_max < ct_read) read_max = ct_read;
        printf("Test %d %d\n", test, ct_read);
    }

    printf("N test: %d, Min: %d, Med: %.1f, Max: %d\n",
           ntests,
           read_min, (0.0 + read_avg) / ntests, read_max);

    delete[] A;
    delete[] out;

    return 0;
}
