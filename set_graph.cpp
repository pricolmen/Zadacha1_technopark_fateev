#include "set_graph.h"
#include <cassert>
#include <vector>

SetGraph::SetGraph(int vertices_count) 
    : vertices_count_(vertices_count) {
    assert(vertices_count >= 0);
    adjacency_sets_.resize(vertices_count_);
    reverse_sets_.resize(vertices_count_);
}

SetGraph::SetGraph(const IGraph& graph) 
    : vertices_count_(graph.VerticesCount()) {
    adjacency_sets_.resize(vertices_count_);
    reverse_sets_.resize(vertices_count_);

    for (int from = 0; from < vertices_count_; ++from) {
        std::vector<int> next_vertices = graph.GetNextVertices(from);
        for (int to : next_vertices) {
            AddEdge(from, to);
        }
    }
}

void SetGraph::AddEdge(int from, int to) {
    assert(from >= 0 && from < vertices_count_);
    assert(to >= 0 && to < vertices_count_);
    adjacency_sets_[from].insert(to);
    reverse_sets_[to].insert(from);
}

int SetGraph::VerticesCount() const {
    return vertices_count_;
}

std::vector<int> SetGraph::GetNextVertices(int vertex) const {
    assert(vertex >= 0 && vertex < vertices_count_);
    
    return std::vector<int>(adjacency_sets_[vertex].begin(), adjacency_sets_[vertex].end());
}

std::vector<int> SetGraph::GetPrevVertices(int vertex) const {
    assert(vertex >= 0 && vertex < vertices_count_);
    return std::vector<int>(reverse_sets_[vertex].begin(), reverse_sets_[vertex].end());
}