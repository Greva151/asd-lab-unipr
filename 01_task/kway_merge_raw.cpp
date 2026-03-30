#include <iostream>
#include <cassert>
#include <cstdlib>
#include <ctime>
#include <algorithm>   // solo per std::sort nel test

// ─────────────────────────────────────────────
//  Costanti
// ─────────────────────────────────────────────
#define MAX_BLOCKS  64
#define MAX_N       4096

// ─────────────────────────────────────────────
//  Nodo del min-heap
// ─────────────────────────────────────────────
struct Node {
    int value;      // valore corrente
    int block_idx;  // da quale blocco proviene
    int elem_idx;   // posizione dentro il blocco
};

// ─────────────────────────────────────────────
//  Min-Heap su array statico
//  (heap binario classico, indicizzato da 0)
// ─────────────────────────────────────────────

// scambia due nodi
static void swap_nodes(Node *a, Node *b) {
    Node tmp = *a;
    *a = *b;
    *b = tmp;
}

// risali verso la radice finché la proprietà heap è rispettata
static void heap_sift_up(Node *heap, int idx) {
    while (idx > 0) {
        int parent = (idx - 1) / 2;
        if (heap[parent].value > heap[idx].value) {
            swap_nodes(&heap[parent], &heap[idx]);
            idx = parent;
        } else break;
    }
}

// scendi verso le foglie finché la proprietà heap è rispettata
static void heap_sift_down(Node *heap, int size, int idx) {
    while (true) {
        int left  = 2 * idx + 1;
        int right = 2 * idx + 2;
        int smallest = idx;

        if (left  < size && heap[left].value  < heap[smallest].value) smallest = left;
        if (right < size && heap[right].value < heap[smallest].value) smallest = right;

        if (smallest == idx) break;
        swap_nodes(&heap[idx], &heap[smallest]);
        idx = smallest;
    }
}

// inserisce un nodo nell'heap
static void heap_push(Node *heap, int *size, Node node) {
    heap[(*size)++] = node;
    heap_sift_up(heap, *size - 1);
}

// estrae il minimo dall'heap
static Node heap_pop(Node *heap, int *size) {
    Node min = heap[0];
    heap[0] = heap[--(*size)];
    heap_sift_down(heap, *size, 0);
    return min;
}

// ─────────────────────────────────────────────
//  K-way Merge su array flat
//
//  Parametri:
//    arr        → array di input (n elementi, blocchi già ordinati)
//    n          → numero totale di elementi
//    block_size → dimensione di ogni blocco
//    out        → array di output (già allocato, dimensione n)
//
//  Letture di arr: esattamente n (una per elemento)
// ─────────────────────────────────────────────
void kway_merge(const int *arr, int n, int block_size, int *out) {
    int k = (n + block_size - 1) / block_size;   // numero di blocchi

    // cursori: inizio e fine di ogni blocco
    int block_start[MAX_BLOCKS];
    int block_end  [MAX_BLOCKS];
    for (int b = 0; b < k; b++) {
        block_start[b] = b * block_size;
        block_end  [b] = block_start[b] + block_size;
        if (block_end[b] > n) block_end[b] = n;  // ultimo blocco più corto
    }

    // heap statico — al massimo k nodi contemporaneamente
    Node heap[MAX_BLOCKS];
    int  heap_size = 0;

    // inizializza: inserisci il primo elemento di ogni blocco
    // → k letture
    for (int b = 0; b < k; b++) {
        if (block_start[b] < block_end[b]) {
            Node node;
            node.value     = arr[block_start[b]];   // ← lettura
            node.block_idx = b;
            node.elem_idx  = block_start[b];
            heap_push(heap, &heap_size, node);
        }
    }

    // merge principale
    // ogni iterazione: 1 estrazione + al più 1 lettura → n letture totali
    int out_idx = 0;
    while (heap_size > 0) {
        Node cur = heap_pop(heap, &heap_size);
        out[out_idx++] = cur.value;

        int next = cur.elem_idx + 1;
        if (next < block_end[cur.block_idx]) {
            Node node;
            node.value     = arr[next];              // ← lettura
            node.block_idx = cur.block_idx;
            node.elem_idx  = next;
            heap_push(heap, &heap_size, node);
        }
    }
}

// ─────────────────────────────────────────────
//  Utilità di stampa
// ─────────────────────────────────────────────
static void print_array(const char *label, const int *a, int n) {
    std::cout << label << ": [";
    for (int i = 0; i < n; i++)
        std::cout << a[i] << (i+1 < n ? ", " : "");
    std::cout << "]\n";
}

static bool is_sorted(const int *a, int n) {
    for (int i = 1; i < n; i++)
        if (a[i-1] > a[i]) return false;
    return true;
}

// ─────────────────────────────────────────────
//  Main — Test
// ─────────────────────────────────────────────
int main() {
    // ── Test 1: piccolo esempio leggibile ────────────────
    std::cout << "=== Test 1: 4 blocchi da 5 ===\n";
    int t1[] = {
         2,  5,  8, 12, 15,    // blocco 0
         3,  7,  9, 11, 18,    // blocco 1
         1,  4,  6, 10, 13,    // blocco 2
        14, 16, 17, 19, 21     // blocco 3
    };
    int out1[20];
    print_array("Input ", t1, 20);
    kway_merge(t1, 20, 5, out1);
    print_array("Output", out1, 20);
    assert(is_sorted(out1, 20));
    std::cout << "OK\n\n";

    // ── Test 2: array da 1000 con blocchi da 30 ──────────
    std::cout << "=== Test 2: 1000 elementi, blocchi da 30 ===\n";
    static int t2[1000];
    static int out2[1000];
    srand(42);

    int block_size = 30;
    int k = (1000 + block_size - 1) / block_size;  // 34 blocchi

    for (int b = 0; b < k; b++) {
        int start = b * block_size;
        int end   = start + block_size;
        if (end > 1000) end = 1000;
        int base = rand() % 1000;
        for (int i = start; i < end; i++)
            t2[i] = base + rand() % 11;        // differenza max 10
        std::sort(t2 + start, t2 + end);       // ordina il blocco
    }

    kway_merge(t2, 1000, block_size, out2);
    assert(is_sorted(out2, 1000));
    std::cout << "Primi 20 valori: ";
    print_array("", out2, 20);
    std::cout << "OK\n\n";

    // ── Test 3: valori negativi ───────────────────────────
    std::cout << "=== Test 3: valori negativi ===\n";
    int t3[] = {
        -50, -30, -10,   0,   5,   // blocco 0
        -45, -20,  -5,   3,  12,   // blocco 1
        -60, -40, -15,  -2,   8    // blocco 2
    };
    int out3[15];
    print_array("Input ", t3, 15);
    kway_merge(t3, 15, 5, out3);
    print_array("Output", out3, 15);
    assert(is_sorted(out3, 15));
    std::cout << "OK\n\n";

    // ── Test 4: un solo blocco (già ordinato) ─────────────
    std::cout << "=== Test 4: un solo blocco ===\n";
    int t4[] = { 1, 3, 5, 7, 9 };
    int out4[5];
    kway_merge(t4, 5, 5, out4);
    print_array("Output", out4, 5);
    assert(is_sorted(out4, 5));
    std::cout << "OK\n\n";

    // ── Test 5: ultimo blocco più corto ───────────────────
    std::cout << "=== Test 5: ultimo blocco incompleto ===\n";
    int t5[] = {
        1, 4, 7, 10, 13,    // blocco 0 (5 elementi)
        2, 5, 8,            // blocco 1 (3 elementi, incompleto)
    };
    int out5[8];
    kway_merge(t5, 8, 5, out5);
    print_array("Output", out5, 8);
    assert(is_sorted(out5, 8));
    std::cout << "OK\n";

    return 0;
}
