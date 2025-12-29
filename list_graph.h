#ifndef LIST_GRAPH_H
#define LIST_GRAPH_H

#include "igraph.h"
#include <vector>

//граф хранящийся в виде массива списков смежности
class ListGraph : public IGraph {
public:
    explicit ListGraph(int vertices_count);
    explicit ListGraph(const IGraph& graph);
    virtual ~ListGraph() override = default;
    
    ListGraph(const ListGraph&) = delete;
    ListGraph& operator=(const ListGraph&) = delete;
    
    virtual void AddEdge(int from, int to) override;
    virtual int VerticesCount() const override;
    virtual std::vector<int> GetNextVertices(int vertex) const override;
    virtual std::vector<int> GetPrevVertices(int vertex) const override;
    
private:
    std::vector<std::vector<int>> adjacency_lists_;
    std::vector<std::vector<int>> reverse_lists_;
    int vertices_count_;
};

#endif //LIST_GRAPH_H