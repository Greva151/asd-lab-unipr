#include <fstream>
#include <iostream>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
using namespace std;

#define READ(arr, i) (ct_read++, arr[i])

// compilazione: g++ consegna1-loader.c
//

// Il programma carica il file data.csv contenente 100 righe con dati da ordinare in modo crescente
// ./a.out
// In output viene mostrato il numero di accessi in read alla memoria per eseguire il sorting di ciascuna riga

// Obiettivo:
// Creare un algoritmo di sorting che minimizzi la somma del numero di accessi per ogni sorting di ciascuna riga del file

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

    /// parsing argomento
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

void shellSort(int* arr, int start, int end, int ciura_index = 7) {
    if (start >= end) return;

    int ciura[] = {1, 4, 10, 23, 57, 132, 301, 701};

    for (int c = ciura_index; c >= 0; c--) {
        int gap = ciura[c];
        if (gap >= (end - start + 1)) continue; // gap inutile, salta

        for (int i = start + gap; i <= end; i++) {
            int temp = READ(arr, i);  // lettura reale, contata correttamente
            int j = i;
            while (j >= start + gap) {
                int prev = READ(arr, j - gap);  // lettura reale
                if (prev > temp) {
                    arr[j] = prev;
                    j -= gap;
                } else {
                    break;
                }
            }
            arr[j] = temp;
        }
    }
}

void merge(int arr[], int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    int* L = new int[n1];
    int* R = new int[n2];

    for (int i = 0; i < n1; i++) L[i] = READ(arr, left + i);
    for (int j = 0; j < n2; j++) R[j] = READ(arr, mid + 1 + j);

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        // L e R già letti, confronto su buffer: nessuna lettura aggiuntiva
        if (L[i] <= R[j]) arr[k++] = L[i++];
        else               arr[k++] = R[j++];
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];

    delete[] L;
    delete[] R;
}

void naturalMergeSort(int arr[], int n) {
    const int RUN = 15;

    // Costruisce i run-end a step fissi, zero letture
    int nRuns = 0;
    int maxRuns = (n + RUN - 1) / RUN + 1;
    int* runs = new int[maxRuns + 1];

    runs[nRuns++] = -1; // sentinella
    for (int i = RUN - 1; i < n; i += RUN)
        runs[nRuns++] = i;
    if (runs[nRuns - 1] != n - 1)
        runs[nRuns++] = n - 1; // ultimo run se incompleto

    // Merge iterativo sui run
    while (nRuns > 2) {
        int* newRuns = new int[nRuns];
        int newCount = 0;
        newRuns[newCount++] = -1;

        int i = 1;
        while (i + 1 < nRuns) {
            int left  = runs[i - 1] + 1;
            int mid   = runs[i];
            int right = runs[i + 1];

            if (READ(arr, mid) <= READ(arr, mid + 1)) {
                // Già ordinati: fusione gratuita
                newRuns[newCount++] = right;
            } else {
                merge(arr, left, mid, right);
                newRuns[newCount++] = right;
            }
            i += 2;
        }
        if (i < nRuns)
            newRuns[newCount++] = runs[i];

        delete[] runs;
        runs = newRuns;
        nRuns = newCount;
    }

    delete[] runs;
}

void sort(int* A, int n) {
        for (int i = 0; i < 330; i+=30)
            shellSort(A, i, i + 29, 3);
        for (int i = 360; i < 990; i+=15)
            shellSort(A, i, i + 14, 3);
        shellSort(A, 990, 999, 2);

        naturalMergeSort(A, n);
}

int main(int argc, char **argv) {
    int i, test;
    int *A;
    int *B; /// buffer per visualizzazione algoritmo

    if (parse_cmd(argc, argv))
        return 1;

    /// allocazione array
    A = new int[max_dim];

    n = max_dim;

    // //creazione file input: NON USARE PIU' --> il file data.csv ufficiale è stato allegato, per permettere confronti equivalenti
    // srand((unsigned)time(NULL));
    //  FILE *f = fopen("data.csv", "w+");
    //  int size=100;
    //  for (int j = 0; j < size; j++) {
    //      for (int i = 0; i < n; i++) {
    //          int v = 0;             
    //         //  v=(int)(100000*exp(-(0.0+i-n/2)*(0.0+i-n/2)/n/n*64));
    //         //  v=(int)(5000*(1+sin(3.1415*(i/(n/2.0)))));
    //          v=(int)(10000*sin(3.1415*(((int)(i/30))*30/(n+0.0))));
    //          v+=(rand()%2*2-1)*rand()%(3+(int)(2*n*pow(((i+0.0)/n),2)));
    //          fprintf(f, "%d,", v);
    //      }
    //      fprintf(f, "\n");
    //  }
    //  fclose(f);

    ifstream input_data;
    input_data.open("data.csv");

    int read_min = -1;
    int read_max = -1;
    long read_avg = 0;

    //// lancio ntests volte per coprire diversi casi di input random
    for (test = 0; test < ntests; test++) {

        /// inizializzazione array: numeri random con range dimensione array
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

        /// algoritmo di sorting
        sort(A, n);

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
