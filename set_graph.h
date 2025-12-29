#ifndef SET_GRAPH_H
#define SET_GRAPH_H

#include "igraph.h"
#include <vector>
#include <set>

//граф хранящийся в виде массива множеств
class SetGraph : public IGraph {
public:
    explicit SetGraph(int vertices_count);
    explicit SetGraph(const IGraph& graph);
    virtual ~SetGraph() override = default;

    SetGraph(const SetGraph&) = delete;
    SetGraph& operator=(const SetGraph&) = delete;

    virtual void AddEdge(int from, int to) override;
    virtual int VerticesCount() const override;
    virtual std::vector<int> GetNextVertices(int vertex) const override;
    virtual std::vector<int> GetPrevVertices(int vertex) const override;
    
private:
    std::vector<std::set<int>> adjacency_sets_;
    std::vector<std::set<int>> reverse_sets_;
    int vertices_count_;
};

#endif //SET_GRAPH_H