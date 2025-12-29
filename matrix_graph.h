#ifndef MATRIX_GRAPH_H
#define MATRIX_GRAPH_H

#include "igraph.h"
#include <vector>

//граф хранящийся в виде матрицы смежности
class MatrixGraph : public IGraph {
public:
    explicit MatrixGraph(int vertices_count);
    explicit MatrixGraph(const IGraph& graph);
    virtual ~MatrixGraph() override = default;
    
    MatrixGraph(const MatrixGraph&) = delete;
    MatrixGraph& operator=(const MatrixGraph&) = delete;

    virtual void AddEdge(int from, int to) override;
    virtual int VerticesCount() const override;
    virtual std::vector<int> GetNextVertices(int vertex) const override;
    virtual std::vector<int> GetPrevVertices(int vertex) const override;
    
private:
    std::vector<std::vector<bool>> adjacency_matrix_;
    int vertices_count_;
};

#endif //MATRIX_GRAPH_H