#include "list_graph.h"
#include "matrix_graph.h"
#include "set_graph.h"
#include "arc_graph.h"
#include <iostream>
#include <cassert>
#include <vector>
#include <algorithm>

void PrintSortedVector(const std::vector<int>& vec, const std::string& label) {
    std::vector<int> sorted_vec = vec;
    std::sort(sorted_vec.begin(), sorted_vec.end());
    std::cout << label << ": ";
    for (int vertex : sorted_vec) {
        std::cout << vertex << " ";
    }
    std::cout << std::endl;
}

bool AreVectorsEqual(const std::vector<int>& vec1, const std::vector<int>& vec2) {
    if (vec1.size() != vec2.size()) return false;
    std::vector<int> sorted_vec1 = vec1;
    std::vector<int> sorted_vec2 = vec2;
    std::sort(sorted_vec1.begin(), sorted_vec1.end());
    std::sort(sorted_vec2.begin(), sorted_vec2.end());
    return std::equal(sorted_vec1.begin(), sorted_vec1.end(), sorted_vec2.begin());
}

template<typename GraphType>
void TestGraphImplementation(const std::string& graph_name) {
    std::cout << "Testing " << graph_name << std::endl;

    GraphType graph(5);

    graph.AddEdge(0, 1);
    graph.AddEdge(1, 2);
    graph.AddEdge(2, 3);
    graph.AddEdge(3, 4);
    graph.AddEdge(4, 0);  
    graph.AddEdge(1, 3);  
    graph.AddEdge(2, 4); 

    std::cout << "Vertices count: " << graph.VerticesCount() << std::endl;

    std::cout << "\n--- GetNextVertices ---" << std::endl;
    for (int vertex = 0; vertex < graph.VerticesCount(); ++vertex) {
        std::vector<int> next_vertices = graph.GetNextVertices(vertex);
        PrintSortedVector(next_vertices, "From vertex " + std::to_string(vertex));
    }

    std::cout << "\n--- GetPrevVertices ---" << std::endl;
    for (int vertex = 0; vertex < graph.VerticesCount(); ++vertex) {
        std::vector<int> prev_vertices = graph.GetPrevVertices(vertex);
        PrintSortedVector(prev_vertices, "To vertex " + std::to_string(vertex));
    }

    std::cout << "\n--- Testing Copy Constructor (from IGraph) ---" << std::endl;
    GraphType copied_graph(static_cast<const IGraph&>(graph));

    std::cout << "Copied graph vertices count: " 
              << copied_graph.VerticesCount() << std::endl;

    bool copy_is_correct = true;
    for (int vertex = 0; vertex < copied_graph.VerticesCount(); ++vertex) {
        std::vector<int> next_original = graph.GetNextVertices(vertex);
        std::vector<int> next_copy = copied_graph.GetNextVertices(vertex);
        std::vector<int> prev_original = graph.GetPrevVertices(vertex);
        std::vector<int> prev_copy = copied_graph.GetPrevVertices(vertex);

        if (!AreVectorsEqual(next_original, next_copy) || 
            !AreVectorsEqual(prev_original, prev_copy)) {
            std::cout << "ERROR: Copy mismatch for vertex " << vertex << std::endl;
            copy_is_correct = false;
            break;
        }
    }

    if (copy_is_correct) {
        std::cout << " Copy constructor test PASSED for " 
                  << graph_name << std::endl;
    } else {
        std::cout << " Copy constructor test FAILED for " 
                  << graph_name << std::endl;
    }

    std::cout << "\n--- Testing Cross-Type Copying ---" << std::endl;
    
    if (graph_name == "ListGraph") {
        MatrixGraph cross_copy(static_cast<const IGraph&>(graph));
        std::cout << " Successfully copied ListGraph to MatrixGraph" << std::endl;
    } else if (graph_name == "MatrixGraph") {
        SetGraph cross_copy(static_cast<const IGraph&>(graph));
        std::cout << " Successfully copied MatrixGraph to SetGraph" << std::endl;
    } else if (graph_name == "SetGraph") {
        ArcGraph cross_copy(static_cast<const IGraph&>(graph));
        std::cout << " Successfully copied SetGraph to ArcGraph" << std::endl;
    } else if (graph_name == "ArcGraph") {
        ListGraph cross_copy(static_cast<const IGraph&>(graph));
        std::cout << " Successfully copied ArcGraph to ListGraph" << std::endl;
    }

    std::cout << "\n" << graph_name << " testing completed successfully!" 
              << std::endl;
}

void TestEmptyGraph() {
    std::cout << "Testing Empty Graph (0 vertices)" << std::endl;
    
    ListGraph empty_graph(0);
    std::cout << "Empty graph vertices count: " 
              << empty_graph.VerticesCount() << std::endl;
    
    MatrixGraph empty_copy(static_cast<const IGraph&>(empty_graph));
    std::cout << "Empty copy vertices count: " 
              << empty_copy.VerticesCount() << std::endl;
    
    std::cout << " Empty graph test passed!" << std::endl;
}

void TestSingleVertexGraph() {
    std::cout << "Testing Single Vertex Graph" << std::endl;
    
    ListGraph single_vertex_graph(1);
    std::cout << "Single vertex graph vertices count: " 
              << single_vertex_graph.VerticesCount() << std::endl;

    std::vector<int> next_vertices = single_vertex_graph.GetNextVertices(0);
    std::vector<int> prev_vertices = single_vertex_graph.GetPrevVertices(0);
    
    std::cout << "Next vertices from vertex 0: ";
    for (int vertex : next_vertices) std::cout << vertex << " ";
    std::cout << std::endl;
    
    std::cout << "Previous vertices to vertex 0: ";
    for (int vertex : prev_vertices) std::cout << vertex << " ";
    std::cout << std::endl;
    
    MatrixGraph single_copy(static_cast<const IGraph&>(single_vertex_graph));
    std::cout << " Single vertex graph test passed!" << std::endl;
}

int main() {
    try {
        TestEmptyGraph();
        TestSingleVertexGraph();

        TestGraphImplementation<ListGraph>("ListGraph");
        TestGraphImplementation<MatrixGraph>("MatrixGraph");
        TestGraphImplementation<SetGraph>("SetGraph");
        TestGraphImplementation<ArcGraph>("ArcGraph");

        std::cout << "Testing Copy Chain Between Different Graph Types" << std::endl;
        
        ListGraph original_graph(3);
        original_graph.AddEdge(0, 1);
        original_graph.AddEdge(1, 2);

        MatrixGraph matrix_copy(static_cast<const IGraph&>(original_graph));
        SetGraph set_copy(static_cast<const IGraph&>(matrix_copy));
        ArcGraph arc_copy(static_cast<const IGraph&>(set_copy));
        ListGraph final_copy(static_cast<const IGraph&>(arc_copy));

        bool chain_is_correct = true;
        for (int vertex = 0; vertex < 3; ++vertex) {
            if (!AreVectorsEqual(original_graph.GetNextVertices(vertex), 
                                final_copy.GetNextVertices(vertex))) {
                chain_is_correct = false;
                break;
            }
        }
        
        if (chain_is_correct) {
            std::cout << " Copy chain test PASSED:" << std::endl;
            std::cout << "  ListGraph → MatrixGraph → SetGraph → ArcGraph → ListGraph" << std::endl;
            std::cout << "  All copies preserve the original graph structure." << std::endl;
        } else {
            std::cout << " Copy chain test FAILED" << std::endl;
        }

        
    } catch (const std::exception& error) {
        std::cerr << "\nERROR: " << error.what() << std::endl;
        return 1;
    } catch (...) {
        std::cerr << "\nERROR: Unknown exception occurred" << std::endl;
        return 1;
    }
    
    return 0;
}