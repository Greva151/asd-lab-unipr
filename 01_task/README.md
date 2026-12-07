# 01 · Ordinamento con minimizzazione degli accessi in memoria

Un algoritmo di ordinamento progettato per un dataset specifico (`data.csv`: 100 array da 1000 interi) con un obiettivo preciso: **ridurre il numero di letture da array** (`ct_read`). La lettura di una variabile costa 0, la lettura di un elemento di un array costa 1.

Vincoli del progetto: non usare gli algoritmi di ordinamento visti a lezione (fatta eccezione per la funzione di merge) e fare meglio del quicksort di riferimento.

## Idea

L'algoritmo sfrutta la struttura dei dati invece di trattarli come generici:

1. **Divisione**: l'array viene diviso in due metà.
2. **Ordinamento locale con Shell sort a gap fissi**:
   - la metà sinistra, quasi ordinata, viene ordinata in modo **crescente** con gap `{5, 1}`;
   - la metà destra, più disordinata, viene ordinata in modo **decrescente** con gap `{9, 4, 1}`.
3. **Merge bitonico**: le due metà formano una sequenza bitonica, quindi si fondono leggendo dai due estremi (`i` dall'inizio, `j` dalla fine) e prendendo ogni volta il minore.
4. **Niente copia finale**: invece di ricopiare il buffer di output nell'array originale, si scambiano i puntatori. Questo risparmia una scansione completa (~1000 letture).

Ogni valore letto viene tenuto in una variabile locale, così da non rileggere lo stesso elemento.

## Risultati

Letture per array da 1000 elementi, su 100 test:

| Minimo | Media | Massimo |
|---|---|---|
| 10 269 | 10 505.5 | 10 854 |

I gap sono tarati su questo dataset: su dati con un'altra distribuzione le prestazioni cambiano.

## Esecuzione

```bash
g++ -std=c++17 -O2 task.cpp -o task
./task          # stampa le letture di ogni test e le statistiche finali
./task -v       # stampa anche gli array prima e dopo l'ordinamento
```

`algo.cpp` raccoglie gli altri algoritmi provati durante lo sviluppo (heap sort, smooth sort, radix sort, k-way merge, ...).

Autori: Stevan Music, Gregorio Maria Vallé.
