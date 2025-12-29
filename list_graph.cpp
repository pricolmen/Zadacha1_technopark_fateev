#include "list_graph.h"
#include <cassert>
#include <algorithm>

ListGraph::ListGraph(int vertices_count) 
    : vertices_count_(vertices_count) {
    assert(vertices_count >= 0);
    adjacency_lists_.resize(vertices_count_);
    reverse_lists_.resize(vertices_count_);
}

ListGraph::ListGraph(const IGraph& graph) 
    : vertices_count_(graph.VerticesCount()) {
    adjacency_lists_.resize(vertices_count_);
    reverse_lists_.resize(vertices_count_);
    //копируем все рёбра из исходного графа
    for (int from = 0; from < vertices_count_; ++from) {
        std::vector<int> next_vertices = graph.GetNextVertices(from);
        for (int to : next_vertices) {
            AddEdge(from, to);
        }
    }
}

void ListGraph::AddEdge(int from, int to) {
    assert(from >= 0 && from < vertices_count_);
    assert(to >= 0 && to < vertices_count_);
    
    adjacency_lists_[from].push_back(to);
    reverse_lists_[to].push_back(from);
}

int ListGraph::VerticesCount() const {
    return vertices_count_;
}

std::vector<int> ListGraph::GetNextVertices(int vertex) const {
    assert(vertex >= 0 && vertex < vertices_count_);
    return adjacency_lists_[vertex];
}

std::vector<int> ListGraph::GetPrevVertices(int vertex) const {
    assert(vertex >= 0 && vertex < vertices_count_);
    return reverse_lists_[vertex];
}