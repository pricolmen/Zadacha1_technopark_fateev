#ifndef ARC_GRAPH_H
#define ARC_GRAPH_H

#include "igraph.h"
#include <vector>

//граф хранящийся в виде массива рёбер
class ArcGraph : public IGraph {
public:
    explicit ArcGraph(int vertices_count);
    explicit ArcGraph(const IGraph& graph);
    virtual ~ArcGraph() override = default;

    ArcGraph(const ArcGraph&) = delete;
    ArcGraph& operator=(const ArcGraph&) = delete;

    virtual void AddEdge(int from, int to) override;
    virtual int VerticesCount() const override;
    virtual std::vector<int> GetNextVertices(int vertex) const override;
    virtual std::vector<int> GetPrevVertices(int vertex) const override;
    
private:
    std::vector<std::pair<int, int>> edges_;
    int vertices_count_;
};

#endif //ARC_GRAPH_H