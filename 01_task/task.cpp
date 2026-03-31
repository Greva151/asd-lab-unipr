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

bool is_ordered(int *A, int dim) {
    for(int i = 0; i < dim - 1; i++)
        if(A[i] > A[i + 1]) {
            cout << "Error: " << A[i] << " > " << A[i + 1] << endl; 
            return false;
        }
    return true; 
}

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

void bitonic_sort(int a[], int n) {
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

    shell_asc(0, mid);
    shell_desc(mid, n - mid);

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
        bitonic_sort(A, n); 

        if (details) {
            printf("Output:\n");
            print_array(A, n);
        }

        is_ordered(A, n); 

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
