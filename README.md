# Algorithms and Data Structures Laboratory

Sei progetti in C++ sviluppati per il Laboratorio di Algoritmi e Strutture Dati (Laurea Triennale in Informatica, Università di Parma, A.A. 2025/2026).

Le strutture dati (heap, union-find, liste di adiacenza, vettori dinamici, tabelle di programmazione dinamica) sono implementate da zero, senza container della STL. Le visualizzazioni sono generate in formato [Graphviz](https://graphviz.org/) (`.dot`).

## Progetti

| # | Progetto | Argomenti |
|---|---|---|
| 01 | [Ordinamento con minimizzazione degli accessi in memoria](01_task) | Shell sort adattivo, merge bitonico, analisi delle letture |
| 02 | [Algoritmi su alberi binari](02_task) | flip, profondità/altezza, bilanciamento in O(n), completezza, Lowest Common Ancestor |
| 03 | [Ricerca di cammini con sequenza di valori](03_task) | DFS, backtracking, rilevamento cicli |
| 04 | [Cammini minimi: Dijkstra con heap e Bellman-Ford](04_task) | min-heap con `decrease_key` in O(log n), archi negativi, cicli negativi |
| 05 | [Clustering gerarchico dei capoluoghi italiani](05_task) | MST di Kruskal, union-find con union by rank e path compression |
| 06 | **[Diff strutturale di codice C++ con Needleman-Wunsch](06_task)** | automa a stati finiti (tokenizer), programmazione dinamica, funzione di score |

Il progetto più completo è il **06**: confronta due versioni di un file C++ token per token, invece che riga per riga, e descrive le modifiche (rinomine, cambi di tipo, righe aggiunte o tolte) dando priorità alla struttura dei blocchi `{ }`. La cartella [`06_task/ricerca`](06_task/ricerca) raccoglie gli appunti di teoria scritti durante lo sviluppo.

## Compilazione

Ogni progetto è un singolo file e si compila con un compilatore C++17:

```bash
cd 06_task
g++ -std=c++17 -Wall -Wextra -O2 task.cpp -o task
```

Le istruzioni per eseguire ciascun progetto sono nel README della sua cartella. Per trasformare i file `.dot` in immagini serve Graphviz (`dot` / `neato`).

## Autori

- Gregorio Maria Vallé
- Stevan Music (co-autore del progetto 01)

Alcune parti di supporto (stampa in formato `.dot`, alcuni `main` di prova) sono state generate con l'aiuto di un LLM e sono segnalate nei commenti del codice.
