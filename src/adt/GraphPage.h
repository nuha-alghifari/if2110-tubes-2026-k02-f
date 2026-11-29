#ifndef GRAPHPAGE_H
#define GRAPHPAGE_H
#include <stdbool.h>
#include "linkedlistPage.h"

#define INVALID_IDX -1

typedef struct vertex {
    int info;
    LinkedlistPage Edge;   // halaman tujuan dari vertex ini
} Vertex;

typedef struct graph {
    Vertex *node;
    int length_vertex;
    int capacity;
} Graph;

void createGraph(Graph *g); // buat graph kosong
void destroyGraph(Graph *g);// bebaskan seluruh vertex dan edge, graph kembali kosong
Vertex newVertex(int p); // vertex baru tanpa edge
bool insertVertex(Graph *g, int p);//insert p ke graph`
void deleteVertex(Graph *g, int p);// hapus vertex p beserta semua edge p
int SearchVertexIdx(const Graph *g, int p);// cari indeks vertex
bool addEdge(Graph *g, int from, int to);// false jika vertex tidak ada 
void deleteEdge(Graph *g, int from, int to); //hapus jika ada edge
bool isEdge(const Graph *g, int from, int to); // true jika ada edge

#endif