#include <fstream>
#include <iostream>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
using namespace std;

#define READ(arr, i) (ct_read++, arr[i])

int ct_swap = 0;
int ct_cmp = 0;
int ct_read = 0;

int max_dim = 0;
int ntests = 100;
int ndiv = 1;
int details = 0;
int graph = 0;
int MIN = 0;  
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
        else              arr[k++] = R[j++];
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];

    delete[] L;
    delete[] R;
}

void radix_sort_DnC(int a[], int level, int l, int r) {
    if (l == r || level < 0) return;
    int left = l, right = r;
    while (left <= right) {
        while (!(a[left] >> level & 1)) {
            ++left;
            ct_read++; 
        }
        ct_read++; 
        while (a[right] >> level & 1) {
            --right;
            ct_read++; 
        }
        if (left <= right) {
            swap(a[left], a[right]);
            ct_read += 2; 
            ++left;
            --right;
        }
    }
    if (left < r)
        radix_sort_DnC(a, level - 1, left, r);
    if (l < right)
        radix_sort_DnC(a, level - 1, l, right);
}

/**
 * Radix Sort (MSD, Base 2)
 * Average complexity: O(nlogk)
 * Best Case: O(nlogk)
 * Worst Case: O(nlogk)
 * Space: O(logk)
 * Not Stable (Can make it Stable)
 */ 
void radix_sort(int a[], int n) {
    int level = 0;
    while ((1 << level) < n) ++level;
    radix_sort_DnC(a, level, 0, n - 1);
}

int gaps[] = {1750, 701, 301, 132, 57, 23, 10, 4, 1};

/**
 * Shell Sort Optimize
 * gaps: {1750, 701, 301, 132, 57, 23, 10, 4, 1}
 * Ciura, 2001
 * Average complexity: unknown
 * Best Case: O(n)
 * Worst Case: unknown
 * Space: O(1)
 * Not Stable
 */ 
void shell_sort(int a[], int n) {
    for (int gap : gaps) {
        ct_read++; 
        for (int i = gap; i < n; ++i) {
            int cur = a[i];
            ct_read++; 
            int j = i;
            for (; j >= gap && a[j - gap] > cur; j-= gap) {
                a[j] = a[j - gap];
                ct_read += 2; 
            }
            ct_read++; 
            a[j] = cur;
        }
    }
}

int main(int argc, char **argv) {
    int i, test;
    int *A;

    if (parse_cmd(argc, argv))
        return 1;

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

            if(A[i] < MIN)
                MIN = A[i]; 
            
            input_data >> comma;
        }

        if (details) {
            printf("caricato array di dimensione %d\n", n);
            print_array(A, n);
        }

        ct_swap = 0;
        ct_cmp = 0;
        ct_read = 0;

        
        for(int i = 0; i < n / 2; i += 30)            
            shell_sort(A + i, 30);  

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
