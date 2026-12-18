#include "graph.h"


Graph::Graph()
    : vertexCount(0), edgeCount(0) {
}


void Graph::buildFromMatrix(const DynamicArray<DynamicArray<int>>& matrix,
    const DynamicArray<std::string>& vertexNames) {
    names = vertexNames;
    vertexCount = static_cast<int>(vertexNames.getSize());
    adjacencyMatrix = matrix;

    adjacencyList.clear();
    for (int i = 0; i < vertexCount; ++i) {
        DynamicArray<int> neighbors;
        for (int j = 0; j < vertexCount; ++j) {
            if (matrix[i][j] > 0) {
                neighbors.pushBack(j);
            }
        }
        adjacencyList.pushBack(neighbors);
    }

    // Count each edge once, from the upper triangle only
    edgeCount = 0;
    for (int i = 0; i < vertexCount; ++i) {
        for (int j = i + 1; j < vertexCount; ++j) {
            if (matrix[i][j] > 0) {
                ++edgeCount;
            }
        }
    }

    // Incidence matrix: n rows (vertices) x m columns (edges)
    // For edge (u, v) put 1 at rows u and v of its column
    incidenceMatrix.clear();
    for (int i = 0; i < vertexCount; ++i) {
        DynamicArray<int> row;
        row.clear();
        incidenceMatrix.pushBack(row);
    }

    for (int i = 0; i < vertexCount; ++i) {
        for (int j = i + 1; j < vertexCount; ++j) {
            if (matrix[i][j] > 0) {
                for (int vertex = 0; vertex < vertexCount; ++vertex) {
                    int value = (vertex == i || vertex == j) ? 1 : 0;
                    incidenceMatrix[vertex].pushBack(value);
                }
            }
        }
    }
}


int Graph::getVertexCount() const {
    return vertexCount;
}


int Graph::getEdgeCount() const {
    return edgeCount;
}


DynamicArray<int> Graph::bfs(int startVertex) const {
    DynamicArray<int> order;
    if (startVertex < 0 || startVertex >= vertexCount) {
        return order;
    }

    DynamicArray<bool> visited;
    for (int i = 0; i < vertexCount; ++i) {
        visited.pushBack(false);
    }

    DynamicArray<int> queue;
    queue.pushBack(startVertex);
    visited[startVertex] = true;

    std::size_t head = 0;
    while (head < queue.getSize()) {
        int current = queue[head++];
        order.pushBack(current);

        const DynamicArray<int>& neighbors = adjacencyList[current];
        for (std::size_t k = 0; k < neighbors.getSize(); ++k) {
            int next = neighbors[k];
            if (!visited[next]) {
                visited[next] = true;
                queue.pushBack(next);
            }
        }
    }

    return order;
}


void Graph::dfsRecursive(int vertex,
    DynamicArray<bool>& visited,
    DynamicArray<int>& order) const {
    visited[vertex] = true;
    order.pushBack(vertex);

    const DynamicArray<int>& neighbors = adjacencyList[vertex];
    for (std::size_t k = 0; k < neighbors.getSize(); ++k) {
        int next = neighbors[k];
        if (!visited[next]) {
            dfsRecursive(next, visited, order);
        }
    }
}


DynamicArray<int> Graph::dfs(int startVertex) const {
    DynamicArray<int> order;
    if (startVertex < 0 || startVertex >= vertexCount) {
        return order;
    }

    DynamicArray<bool> visited;
    for (int i = 0; i < vertexCount; ++i) {
        visited.pushBack(false);
    }

    dfsRecursive(startVertex, visited, order);
    return order;
}


bool Graph::isConnected() const {
    if (vertexCount == 0) {
        return false;
    }
    DynamicArray<int> order = bfs(0);
    return static_cast<int>(order.getSize()) == vertexCount;
}


const DynamicArray<DynamicArray<int>>& Graph::getAdjacencyMatrix() const {
    return adjacencyMatrix;
}


const DynamicArray<DynamicArray<int>>& Graph::getAdjacencyList() const {
    return adjacencyList;
}


const DynamicArray<DynamicArray<int>>& Graph::getIncidenceMatrix() const {
    return incidenceMatrix;
}


DynamicArray<Edge> Graph::collectEdges() const {
    DynamicArray<Edge> edges;
    for (int i = 0; i < vertexCount; ++i) {
        for (int j = i + 1; j < vertexCount; ++j) {
            if (adjacencyMatrix[i][j] > 0) {
                Edge edge;
                edge.from = i;
                edge.to = j;
                edge.weight = adjacencyMatrix[i][j];
                edges.pushBack(edge);
            }
        }
    }
    return edges;
}


DSU::DSU(int count)
    : parent(), rank() {
    for (int i = 0; i < count; ++i) {
        parent.pushBack(i);
        rank.pushBack(0);
    }
}


int DSU::findRoot(int vertex) {
    // Path compression: every node on the path points to the root
    if (parent[vertex] != vertex) {
        parent[vertex] = findRoot(parent[vertex]);
    }
    return parent[vertex];
}


bool DSU::unite(int first, int second) {
    int rootA = findRoot(first);
    int rootB = findRoot(second);

    if (rootA == rootB) {
        return false;
    }

    // Union by rank: attach the shorter tree under the taller one
    if (rank[rootA] < rank[rootB]) {
        parent[rootA] = rootB;
    }
    else if (rank[rootA] > rank[rootB]) {
        parent[rootB] = rootA;
    }
    else {
        parent[rootB] = rootA;
        rank[rootA] = rank[rootA] + 1;
    }
    return true;
}


// Sort key: weight first, then from, then to
bool edgeComesBefore(const Edge& first, const Edge& second) {
    if (first.weight != second.weight) {
        return first.weight < second.weight;
    }
    if (first.from != second.from) {
        return first.from < second.from;
    }
    return first.to < second.to;
}


void mergeEdgeRanges(DynamicArray<Edge>& edges,
    DynamicArray<Edge>& buffer,
    int left,
    int middle,
    int right) {
    // Merge sorted [left..middle] and [middle+1..right] into buffer
    int i = left;
    int j = middle + 1;
    int k = left; // k points to position in buffer

    while (i <= middle && j <= right) {
        if (edgeComesBefore(edges[j], edges[i])) {
            buffer[k++] = edges[j++];
        }
        else {
            buffer[k++] = edges[i++];
        }
    }
    // Stable sort bc (right) < (left); else (left) 
    while (i <= middle) {
        buffer[k++] = edges[i++];
    }
    while (j <= right) {
        buffer[k++] = edges[j++];
    }

    for (int position = left; position <= right; ++position) {
        edges[position] = buffer[position];
    }
}


void mergeSortRange(DynamicArray<Edge>& edges,
    DynamicArray<Edge>& buffer,
    int left,
    int right) {
    if (left >= right) {
        return;
    }
    int middle = left + (right - left) / 2;
    mergeSortRange(edges, buffer, left, middle); // sort left
    mergeSortRange(edges, buffer, middle + 1, right); // sort right
    mergeEdgeRanges(edges, buffer, left, middle, right); // merge sorted parts
}


void mergeSortEdges(DynamicArray<Edge>& edges) {
    int size = static_cast<int>(edges.getSize());
    if (size <= 1) {
        return;
    }

    // Buffer of the same size, filled with dummy edges first
    DynamicArray<Edge> buffer;
    for (int i = 0; i < size; ++i) {
        Edge placeholder;
        placeholder.from = 0;
        placeholder.to = 0;
        placeholder.weight = 0;
        buffer.pushBack(placeholder);
    }

    mergeSortRange(edges, buffer, 0, size - 1); // recursive
}


MstResult kruskalMst(const Graph& graph) {
    MstResult result;
    result.totalWeight = 0;

    DynamicArray<Edge> edges = graph.collectEdges();
    mergeSortEdges(edges);

    DSU dsu(graph.getVertexCount());
    for (std::size_t i = 0; i < edges.getSize(); ++i) {
        const Edge& edge = edges[i];
        if (dsu.unite(edge.from, edge.to)) {
            result.edges.pushBack(edge);
            result.totalWeight = result.totalWeight + edge.weight;
        }
    }

    return result;
}