#include <stdlib.h>
#include "GraphPage.h"

#define KAPASITAS_AWAL 16

static bool PerbesarGraph(Graph *g) {
    int kapasitasBaru = (g->capacity == 0) ? KAPASITAS_AWAL : g->capacity * 2;
    Vertex *baru = (Vertex *) malloc(sizeof(Vertex) * kapasitasBaru);
    int i;
    if (baru == NULL) return false;
    for (i = 0; i < g->length_vertex; i++) {
        baru[i] = g->node[i];
    }
    free(g->node);
    g->node = baru;
    g->capacity = kapasitasBaru;
    return true;
}

void createGraph(Graph *g) {
    g->node = NULL;
    g->length_vertex = 0;
    g->capacity = 0;
}

void destroyGraph(Graph *g) {
    int i;
    for (i = 0; i < g->length_vertex; i++) {
        deleteAllPage(&g->node[i].Edge);
    }
    free(g->node);
    createGraph(g);
}

Vertex newVertex(int p) {
    Vertex v;
    v.info = p;
    createListPage(&v.Edge);
    return v;
}

bool insertVertex(Graph *g, int p) {
    if (g->length_vertex >= g->capacity && !PerbesarGraph(g)) {
        return false;
    }
    g->node[g->length_vertex] = newVertex(p);
    g->length_vertex++;
    return true;
}

int SearchVertexIdx(const Graph *g, int p) {
    int i;
    for (i = 0; i < g->length_vertex; i++) {
        if (g->node[i].info == p) return i;
    }
    return INVALID_IDX;
}

void deleteVertex(Graph *g, int p) {
    int idx = SearchVertexIdx(g, p);
    int i;
    if (idx == INVALID_IDX) return;
    deleteAllPage(&g->node[idx].Edge);
    for (i = idx; i < g->length_vertex - 1; i++) {
        g->node[i] = g->node[i + 1];
    }
    g->length_vertex--;
    for (i = 0; i < g->length_vertex; i++) {
        deleteAtPage(&g->node[i].Edge, p);
    }
}

bool addEdge(Graph *g, int from, int to) {
    int idFrom = SearchVertexIdx(g, from);
    if (idFrom == INVALID_IDX || SearchVertexIdx(g, to) == INVALID_IDX) return false;
    if (searchPage(g->node[idFrom].Edge, to) != NULL) return true;
    return insertSortedPage(&g->node[idFrom].Edge, to);
}

void deleteEdge(Graph *g, int from, int to) {
    int idFrom = SearchVertexIdx(g, from);
    if (idFrom != INVALID_IDX) {
        deleteAtPage(&g->node[idFrom].Edge, to);
    }
}

bool isEdge(const Graph *g, int from, int to) {
    int idFrom = SearchVertexIdx(g, from);
    return idFrom != INVALID_IDX && searchPage(g->node[idFrom].Edge, to) != NULL;
}