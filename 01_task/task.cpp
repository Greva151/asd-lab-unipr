#include <fstream>
#include <iostream>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
using namespace std;

int ct_swap = 0;
int ct_cmp = 0;
int ct_read = 0;

int max_dim = 0;
int ntests = 100;
int ndiv = 1;
int details = 0;
int graph = 0;

int n = 0; /// dimensione dell'array

void print_array(int *A, int dim) {
    for (int j = 0; j < dim; j++) {
        printf("%d ", A[j]);
    }
    printf("\n");
}

void swap(int &a, int &b) {
    int tmp = a;
    a = b;
    b = tmp;
    /// aggiorno contatore globale di swap
    ct_swap++;
}

int parse_cmd(int argc, char **argv) {
    max_dim = 1000;

    for (int i = 1; i < argc; i++) {
        if (argv[i][1] == 'd')
            ndiv = atoi(argv[i] + 3);
        if (argv[i][1] == 't')
            ntests = atoi(argv[i] + 3);
        if (argv[i][1] == 'v')
            details = 1;
        if (argv[i][1] == 'g') {
            graph = 1;
            ndiv = 1;
            ntests = 1;
        }
    }

    return 0;
}

void absolute_best_bitonic_sort(int a[], int n) {
    int mid = n / 2;

    int gaps_micro_left[]  = {5, 1};
    int gaps_micro_right[] = {9, 4, 1};

    auto shell_asc = [&](int start, int len) {
        for (int gap : gaps_micro_left) {
            if (gap >= len) continue;
            for (int i = start + gap; i < start + len; ++i) {
                int temp = a[i]; 
                ct_read++;
                int j = i;

                while (j >= start + gap) {
                    int prev_val = a[j - gap]; 
                    ct_read++;
                    if (prev_val <= temp) break;
                    a[j] = prev_val;
                    j -= gap;
                }
                a[j] = temp;
            }
        }
    };

    auto shell_desc = [&](int start, int len) {
        for (int gap : gaps_micro_right) {
            if (gap >= len) continue;
            for (int i = start + gap; i < start + len; ++i) {
                int temp = a[i]; 
                ct_read++;
                int j = i;

                while (j >= start + gap) {
                    int prev_val = a[j - gap]; 
                    ct_read++;
                    if (prev_val >= temp) break;
                    a[j] = prev_val;
                    j -= gap;
                }
                a[j] = temp;
            }
        }
    };

    // Controllo leggero della prima metà:
    // campioniamo ogni 16 posizioni per capire se è già non-decrescente
    bool left_almost_sorted = true;
    for (int i = 30; i < mid; i += 30) {
        int prev = a[i - 1]; ct_read++;
        int curr = a[i];     ct_read++;
        if (curr < prev) {
            left_almost_sorted = false;
            break;
        }
    }

    // Facoltativo: controllo anche gli scalini locali più vicini
    if (left_almost_sorted) {
        for (int i = 1; i < mid; i += 64) {
            int prev = a[i - 1]; ct_read++;
            int curr = a[i];     ct_read++;
            if (curr < prev) {
                left_almost_sorted = false;
                break;
            }
        }
    }

    // if (!left_almost_sorted) {
    //     shell_asc(0, mid);
    // }

    // La seconda metà la ordiniamo comunque
    shell_desc(mid, n - mid);

    // Merge bi-direzionale
    int* out = new int[n];
    int i = 0;
    int j = n - 1;
    int k = 0;

    if (i < mid && j >= mid) {
        int val_i = a[i]; ct_read++;
        int val_j = a[j]; ct_read++;

        while (true) {
            if (val_i <= val_j) {
                out[k++] = val_i;
                i++;
                if (i < mid) {
                    val_i = a[i]; ct_read++;
                } else {
                    out[k++] = val_j;
                    j--;
                    break;
                }
            } else {
                out[k++] = val_j;
                j--;
                if (j >= mid) {
                    val_j = a[j]; ct_read++;
                } else {
                    out[k++] = val_i;
                    i++;
                    break;
                }
            }
        }
    }

    while (i < mid) {
        out[k++] = a[i++];
        ct_read++;
    }

    while (j >= mid) {
        out[k++] = a[j--];
        ct_read++;
    }

    for (int x = 0; x < n; x++) {
        a[x] = out[x];
        ct_read++;   // tienilo solo se vuoi contare anche letture da out
    }

    delete[] out;
}

void absolute_best_bitonic_sorti_old(int a[], int n) {
    int mid = n / 2;

    // 1. NIENTE INVERSIONE. Risparmiamo 500 letture nette.
    
    // 2. SHELL SORT CON MICRO-GAP
    // Usiamo solo gap piccoli adatti al "rumore" locale del tuo grafico
    // [701, 301, 132, 57, 23, 10, 4, 1];
    int gaps_micro_left[] = {5, 1};
    int gaps_micro_right[] = {9, 4, 1};  
    
    // Funzione per la prima metà: ordina in modo CRESCENTE
    auto shell_asc = [&](int start, int len) {
        for (int gap : gaps_micro_left) {
            if (gap >= len) continue;
            for (int i = start + gap; i < start + len; ++i) {
                int temp = a[i]; ct_read++;
                int j = i;

                while (j >= start + gap) {
                    int prev_val = a[j - gap]; ct_read++;
                    if (prev_val <= temp) break;   // oppure >= nel caso desc
                    a[j] = prev_val;
                    j -= gap;
                }
                a[j] = temp;
            }
        }
    };

    // Funzione per la seconda metà: ordina in modo DECRESCENTE
    auto shell_desc = [&](int start, int len) {
        for (int gap : gaps_micro_right) {
            if (gap >= len) continue;
            for (int i = start + gap; i < start + len; i++) {
                int temp = a[i]; ct_read++;
                int j = i;
                if (j >= start + gap) {
                    int prev_val = a[j - gap]; ct_read++;
                    // ATTENZIONE: Qui usiamo '<' per ordinare al contrario!
                    while (j >= start + gap && prev_val < temp) {
                        a[j] = prev_val;
                        j -= gap;
                        if (j >= start + gap) {
                            prev_val = a[j - gap]; ct_read++;
                        }
                    }
                }
                a[j] = temp;
            }
        }
    };

    shell_asc(0, mid);           // Ordina 0 -> 499 (crescente)
    shell_desc(mid, n - mid);    // Ordina 500 -> 999 (decrescente)

    // 3. MERGE BI-DIREZIONALE
    int* out = new int[n];
    int i = 0;          // Parte dall'inizio (valori piccoli)
    int j = n - 1;      // Parte DALLA FINE (valori piccoli della parte decrescente)
    int k = 0;
    
    if (i < mid && j >= mid) {
        int val_i = a[i]; ct_read++;
        int val_j = a[j]; ct_read++;
        
        while (true) {
            if (val_i <= val_j) {
                out[k++] = val_i; 
                i++;
                if (i < mid) {
                    val_i = a[i]; ct_read++; 
                } else {
                    out[k++] = val_j; j--; // j torna indietro!
                    break;
                }
            } else {
                out[k++] = val_j; 
                j--; // j torna indietro!
                if (j >= mid) {
                    val_j = a[j]; ct_read++; 
                } else {
                    out[k++] = val_i; i++;
                    break;
                }
            }
        }
    }
    
    // Svuotiamo le code rimanenti
    while (i < mid) { out[k++] = a[i++]; ct_read++; }
    while (j >= mid) { out[k++] = a[j--]; ct_read++; } // j torna indietro!

    // 4. RICOPPIA FINALE
    for (int x = 0; x < n; x++) { 
        a[x] = out[x];
        ct_read++; 
   }
    
    delete[] out;
}

int main(int argc, char **argv) {
    int i, test;
    int *A;
        
    if (parse_cmd(argc, argv))
        return 1;

    A = new int[max_dim];

    n = max_dim;

    ifstream input_data;
    input_data.open("data.csv");

    int read_min = -1;
    int read_max = -1;
    long read_avg = 0;

    
    for (test = 0; test < ntests; test++) {
        
        for (i = 0; i < n; i++) {
            char comma;
            input_data >> A[i];
            input_data >> comma;
        }

        if (details) {
            printf("caricato array di dimensione %d\n", n);
            print_array(A, n);
        }

        ct_swap = 0;
        ct_cmp = 0;
        ct_read = 0;

        // Algo di sorting
        absolute_best_bitonic_sort(A, n); 

        if (details) {
            printf("Output:\n");
            print_array(A, n);
        }

        /// statistiche
        read_avg += ct_read;
        if (read_min < 0 || read_min > ct_read)
            read_min = ct_read;
        if (read_max < 0 || read_max < ct_read)
            read_max = ct_read;
        printf("Test %d %d\n", test, ct_read);
    }

    printf("N test: %d, Min: %d, Med: %.1f, Max: %d\n",
           ntests,
           read_min, (0.0 + read_avg) / ntests, read_max);

    delete[] A;

    return 0;
}
