#include "matrix_graph.h"
#include <cassert>

MatrixGraph::MatrixGraph(int vertices_count) 
    : vertices_count_(vertices_count) {
    assert(vertices_count >= 0);
    adjacency_matrix_.resize(vertices_count_, 
                            std::vector<bool>(vertices_count_, false));
}

MatrixGraph::MatrixGraph(const IGraph& graph) 
    : vertices_count_(graph.VerticesCount()) {
    adjacency_matrix_.resize(vertices_count_, 
                            std::vector<bool>(vertices_count_, false));
    
    //копируем все рёбра из исходного графа
    for (int from = 0; from < vertices_count_; ++from) {
        std::vector<int> next_vertices = graph.GetNextVertices(from);
        for (int to : next_vertices) {
            AddEdge(from, to);
        }
    }
}

void MatrixGraph::AddEdge(int from, int to) {
    assert(from >= 0 && from < vertices_count_);
    assert(to >= 0 && to < vertices_count_);
    adjacency_matrix_[from][to] = true;
}

int MatrixGraph::VerticesCount() const {
    return vertices_count_;
}

std::vector<int> MatrixGraph::GetNextVertices(int vertex) const {
    assert(vertex >= 0 && vertex < vertices_count_);
    std::vector<int> next_vertices;
    for (int i = 0; i < vertices_count_; ++i) {
        if (adjacency_matrix_[vertex][i]) {
            next_vertices.push_back(i);
        }
    }
    return next_vertices;
}

std::vector<int> MatrixGraph::GetPrevVertices(int vertex) const {
    assert(vertex >= 0 && vertex < vertices_count_);
    std::vector<int> prev_vertices;
    for (int i = 0; i < vertices_count_; ++i) {
        if (adjacency_matrix_[i][vertex]) {
            prev_vertices.push_back(i);
        }
    }
    return prev_vertices;
}