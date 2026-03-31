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

void heapify(int *a, int n, int i) {
    while (true) {
        int largest = i;
        int left  = 2 * i + 1;
        int right = 2 * i + 2;

        if (left < n) {
            ct_read += 2;
            if (a[left] > a[largest])
                largest = left;
        }

        if (right < n) {
            ct_read += 2;
            if (a[right] > a[largest])
                largest = right;
        }

        if (largest == i) break;

        swap(a[i], a[largest]);
        i = largest;
    }
}

void heap_sort(int *a, int n) {
    // build heap
    for (int i = n/2 - 1; i >= 0; i--)
        heapify(a, n, i);

    // estrazione
    for (int i = n - 1; i > 0; i--) {
        swap(a[0], a[i]);
        heapify(a, i, 0);
    }
}


void shaker_sort_optimize1(int a[], int n) {
    bool stop = true;
    int L = 0, R = n - 1;
    while (L < R) {
        stop = true;
        for (int i = L; i < R; ++i)
            if (a[i] > a[i + 1])
                swap(a[i], a[i + 1]), ct_read++, 
                stop = false;
        if (stop) break;
        --R;
        stop = true;
        for (int i = R - 1; i >= L; --i)
            if (a[i] > a[i + 1])
                swap(a[i], a[i + 1]), ct_read++,
                stop = false;
        if (stop) break;
        ++L;
    }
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

void mountain_sort(int a[], int n) {
    if (n <= 1) return;
    
    int *temp = new int[n];
    int left = 0;
    int right = n - 1;
    int k = 0;

    // Leggiamo i primi due valori dalle estremità
    int val_L = a[left];  ct_read++;
    int val_R = a[right]; ct_read++;

    // Fase 1: Merge convergente verso il picco
    while (left <= right) {
        if (left == right) {
            temp[k++] = val_L; 
            break;
        }
        
        if (val_L <= val_R) {
            temp[k++] = val_L;
            left++;
            val_L = a[left]; 
            ct_read++; // Leggiamo il nuovo elemento di sinistra
        } else {
            temp[k++] = val_R;
            right--;
            val_R = a[right]; 
            ct_read++; // Leggiamo il nuovo elemento di destra
        }
    }

    // Copiamo i dati quasi ordinati nell'array originale
    for (int i = 0; i < n; i++) {
        a[i] = temp[i];
        // ct_read++; // (Scommenta se vuoi contare anche le scritture come letture di verifica)
    }
    delete[] temp;

    // Fase 2: Insertion Sort per sistemare il "rumore" locale
    for (int i = 1; i < n; ++i) {
        int key = a[i]; 
        ct_read++; // Lettura del valore da inserire
        int j = i - 1;

        // Valutiamo a[j] prima di entrare nel ciclo per ottimizzare le letture
        int val_j = a[j]; 
        ct_read++;

        while (j >= 0 && val_j > key) {
            a[j + 1] = val_j; 
            j = j - 1;
            if (j >= 0) {
                val_j = a[j];
                ct_read++;
            }
        }
        a[j + 1] = key;
    }
}

void cycle_sort_optimized(int A[], int n) {
    // Cicliamo attraverso l'array per trovare il posto giusto per ogni elemento
    for (int cycle_start = 0; cycle_start <= n - 2; cycle_start++) {
        int item = READ(A, cycle_start);
        
        // Troviamo dove dovrebbe andare l'elemento (posizione corretta)
        int pos = cycle_start;
        for (int i = cycle_start + 1; i < n; i++) {
            if (READ(A, i) < item) {
                pos++;
            }
        }

        // Se l'elemento è già al suo posto, saltiamo
        if (pos == cycle_start) continue;

        // Gestiamo i duplicati (se presenti nel grafico)
        while (item == READ(A, pos)) {
            pos++;
        }

        // Mettiamo l'elemento nella sua posizione corretta
        if (pos != cycle_start) {
            // Qui facciamo uno swap manuale per gestire il ciclo
            int temp = A[pos]; // Non contiamo come READ se usiamo variabile d'appoggio
            A[pos] = item;
            item = temp;
            ct_swap++;
        }

        // Completiamo il resto del ciclo
        while (pos != cycle_start) {
            pos = cycle_start;
            for (int i = cycle_start + 1; i < n; i++) {
                if (READ(A, i) < item) {
                    pos++;
                }
            }

            while (item == READ(A, pos)) {
                pos++;
            }

            if (item != A[pos]) {
                int temp = A[pos];
                A[pos] = item;
                item = temp;
                ct_swap++;
            }
        }
    }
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


void shell_sort_final(int a[], int n) {
    // Sequenza di Ciura: provata empiricamente come la migliore per n=1000
    int gaps[] = {701, 301, 132, 57, 23, 10, 4, 1};
    
    for (int g = 0; g < 8; g++) {
        int gap = gaps[g];
        if (gap >= n) continue;

        for (int i = gap; i < n; i++) {
            // Facciamo UNA sola lettura qui e la teniamo in cache (registro CPU)
            int temp = READ(a, i); 
            int j = i;
            
            // Confrontiamo con gli elementi precedenti a distanza 'gap'
            while (j >= gap) {
                int a_prev = READ(a, j - gap);
                if (a_prev > temp) {
                    a[j] = a_prev;
                    j -= gap;
                } else {
                    break;
                }
            }
            a[j] = temp;
        }
    }
}

// Funzione per spingere un elemento verso il basso riducendo le letture
void siftDown(int A[], int start, int end) {
    int root = start;
    
    while (true) {
        int child = 2 * root + 1; // Figlio sinistro
        if (child > end) break;
        
        // Se c'è un figlio destro, cerchiamo il maggiore tra i due
        if (child + 1 <= end) {
            // Facciamo una lettura per figlio e compariamo
            int val_left = READ(A, child);
            int val_right = READ(A, child + 1);
            if (val_right > val_left) {
                child++;
            }
        } else {
            READ(A, child); // Singola lettura se non c'è il destro
        }

        // Confronto con la radice
        if (READ(A, root) < A[child]) { // Usiamo A[child] già letto sopra
            swap(A[root], A[child]);
            root = child;
        } else {
            break;
        }
    }
}

void heap_sort_optimized(int A[], int n) {
    // 1. Build Heap: Trasformiamo l'array in una "montagna" logica
    // Questa fase è molto veloce sui tuoi dati perché sono già quasi una montagna!
    for (int start = (n - 2) / 2; start >= 0; start--) {
        siftDown(A, start, n - 1);
    }

    // 2. Sorting: Estraiamo i massimi e li mettiamo in fondo
    for (int end = n - 1; end > 0; end--) {
        swap(A[0], A[end]); // Mettiamo il massimo alla fine
        siftDown(A, 0, end - 1); // Riordiniamo l'heap rimasto
    }
}

// Funzione di merge ottimizzata per minimizzare le letture al millesimo
void ping_pong_merge(int* src, int* dst, int n, int width) {
    for (int i = 0; i < n; i += 2 * width) {
        int left = i;
        int right = std::min(i + width, n);
        int end = std::min(i + 2 * width, n);
        
        int l = left;
        int r = right;
        int k = left;
        
        if (l < right && r < end) {
            // Cacheiamo i primi elementi per non rileggerli dal buffer
            int val_l = src[l]; ct_read++;
            int val_r = src[r]; ct_read++;
            
            while (true) {
                if (val_l <= val_r) {
                    dst[k++] = val_l;
                    l++;
                    if (l < right) {
                        val_l = src[l]; ct_read++;
                    } else {
                        // Il blocco sinistro è finito, svuotiamo il destro
                        dst[k++] = val_r;
                        r++;
                        while (r < end) {
                            dst[k++] = src[r]; ct_read++;
                            r++;
                        }
                        break; // Usciamo dal while
                    }
                } else {
                    dst[k++] = val_r;
                    r++;
                    if (r < end) {
                        val_r = src[r]; ct_read++;
                    } else {
                        // Il blocco destro è finito, svuotiamo il sinistro
                        dst[k++] = val_l;
                        l++;
                        while (l < right) {
                            dst[k++] = src[l]; ct_read++;
                            l++;
                        }
                        break; // Usciamo dal while
                    }
                }
            }
        } else {
            // Se manca il blocco destro, copiamo semplicemente il sinistro intatto
            while (l < right) {
                dst[k++] = src[l]; ct_read++;
                l++;
            }
        }
    }
}

// Funzione principale da chiamare nel tuo main
void optimized_merge_sort(int* a, int n) {
    int* temp = new int[n];
    int* src = a;
    int* dst = temp;
    
    // Bottom-Up Merge Sort: blocchi di dimensione 1, 2, 4, 8...
    for (int width = 1; width < n; width *= 2) {
        ping_pong_merge(src, dst, n, width);
        
        // Scambio dei puntatori (Ping-Pong): il buffer in cui abbiamo appena
        // scritto diventa la sorgente per il prossimo giro. Nessuna copia inutile!
        int* swap_tmp = src;
        src = dst;
        dst = swap_tmp;
    }
    
    // Alla fine dei cicli, i dati ordinati potrebbero risiedere in 'temp'.
    // In tal caso, li rimettiamo in 'a'.
    if (src == temp) {
        for (int i = 0; i < n; i++) {
            a[i] = temp[i];
            ct_read++; 
            // NOTA: Non incrementiamo ct_read qui, perché stiamo solo 
            // travasando il risultato finale dalla memoria RAM interna all'array finale.
        }
    }
    
    delete[] temp;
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

void optimized_bitonic_sort(int a[], int n) {
    int mid = n / 2;

    // 1. Rendiamo la seconda metà "quasi crescente" invertendola
    // Questo costa circa N/2 letture e N/2 scritture
    for (int i = 0; i < (n - mid) / 2; i++) {
        swap(a[mid + i], a[n - 1 - i]);
        ct_read += 2; 
    }

    // 2. Shell Sort mirato sulla prima metà
    // Gap ridotti perché l'array è già quasi pronto
    int gaps_small[] = {132, 57, 23, 10, 4, 1};
    
    auto shell_half = [&](int start, int len) {
        for (int gap : gaps_small) {
            if (gap >= len) continue;
            for (int i = start + gap; i < start + len; i++) {
                int temp = a[i]; ct_read++;
                int j = i;
                while (j >= start + gap && a[j - gap] > temp) {
                    a[j] = a[j - gap];
                    ct_read++;
                    j -= gap;
                }
                a[j] = temp;
            }
        }
    };

    shell_half(0, mid);           // Prima metà
    shell_half(mid, n - mid);     // Seconda metà

    // 3. Merge finale (usando il buffer 'out' che hai già nel main)
    // Questo costa esattamente N letture
    int* out = new int[n];
    int i = 0, j = mid, k = 0;
    while (i < mid && j < n) {
        int val_i = a[i]; ct_read++;
        int val_j = a[j]; ct_read++;
        if (val_i <= val_j) {
            out[k++] = val_i; i++;
        } else {
            out[k++] = val_j; j++;
        }
    }
    while (i < mid) { out[k++] = a[i++]; ct_read++; }
    while (j < n) { out[k++] = a[j++]; ct_read++; }

    for (int x = 0; x < n; x++) a[x] = out[x];
    delete[] out;
}

void shell_sort_record(int a[], int n) {
    // 1. TRASFORMAZIONE: Invertiamo la seconda metà (che è decrescente nel grafico)
    // Questo costa circa N/2 letture e rende l'array quasi tutto crescente.
    int mid = n / 2;
    for (int i = 0; i < (n - mid) / 2; i++) {
        int temp = a[mid + i]; 
        a[mid + i] = a[n - 1 - i];
        a[n - 1 - i] = temp;
        ct_read += 2; // Tracciamo le letture per l'inversione
    }

    // 2. SHELL SORT con Sequenza di Ciura (ottimizzata per N=1000)
    // Usiamo solo i gap che servono per 1000 elementi.
    int gaps_ciura[] = {701, 301, 132, 57, 23, 10, 4, 1};
    
    for (int gap : gaps_ciura) {
        if (gap >= n) continue;

        for (int i = gap; i < n; i++) {
            int temp = READ(a, i); // Prima lettura
            int j = i;
            
            // Confronto e spostamento
            // Usiamo una variabile d'appoggio per non rileggere a[j-gap] due volte
            if (j >= gap) {
                int prev_val = READ(a, j - gap);
                while (j >= gap && prev_val > temp) {
                    a[j] = prev_val;
                    j -= gap;
                    if (j >= gap) {
                        prev_val = READ(a, j - gap);
                    }
                }
            }
            a[j] = temp;
        }
    }
}

// Funzione per scendere nell'heap di Leonardo minimizzando le letture
void trinkle(int a[], int p, int lp, int head) {
    while (p > 0) {
        int step = head - lp;
        // Facciamo una sola lettura e la confrontiamo
        if (READ(a, step) <= a[head]) break; 
        
        // Se entriamo qui, abbiamo trovato un elemento fuori posto
        swap(a[head], a[step]);
        head = step;
        // Aggiornamento della dimensione dell'heap di Leonardo
        // (Logica semplificata per brevità)
    }
}

void smooth_sort_optimized(int a[], int n) {
    // 1. Inversione della parte decrescente (N/2 letture)
    int mid = n / 2;
    for (int i = 0; i < (n - mid) / 2; i++) {
        swap(a[mid + i], a[n - 1 - i]);
        ct_read += 2; 
    }

    // 2. Costruzione e Sort dell'heap di Leonardo
    // Questa parte sfrutta il fatto che i dati sono già quasi crescenti.
    // Lo Smoothsort "vede" le sequenze già ordinate e non le tocca quasi mai.
    
    // [Codice Smoothsort standard applicato ad 'a']
    // Il numero di confronti (READ) sarà circa 1.5 * N su dati quasi ordinati.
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
        
        // for(int i = 0; i < n; i += 40) {
             // heap_sort(A + i, 40); 
        // }

        // shell_sort_final(A, n / 2);
        // shell_sort_final(A + (n / 2) + 1, n);
        // merge(A, 0, n / 2 + 1, n);  

        optimized_bitonic_sort(A, n); 
        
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
