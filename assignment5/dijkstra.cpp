/* add whatever you want*/
#include "dijkstra.h"

Dijkstra::Dijkstra(Graph* graph) {
    g = graph;
    h = new Heap(graph->vertex_count);
}

void Dijkstra::get_fastest_path(const std::string& source, const std::string& destination) {
    int INF = 1000000;  // max
    int* distances = new int[g->vertex_count];
    int* parents = new int[g->vertex_count];
    bool* visited = new bool[g->vertex_count];
    std::string* path = new std::string[g->vertex_count];

    for (int i = 0; i < g->vertex_count; i++) {
        distances[i] = INF;
        parents[i] = -1;
        visited[i] = false;
    }

    int sourceIndex = -1, destinationIndex = -1;
    for (int i = 0; i < g->vertex_count; i++) {
        if (g->vertices[i]->name == source) sourceIndex = i;
        if (g->vertices[i]->name == destination) destinationIndex = i;
    }

    if (sourceIndex == -1 || destinationIndex == -1) {
        std::cerr << "Source or destination not found in the graph." << std::endl;
        delete[] distances;
        delete[] parents;
        delete[] visited;
        delete[] path;
        return;
    }

    distances[sourceIndex] = 0;
    h->insert(0, source);

    while (!h->empty()) {
        int current_distance = h->nodes[0]->key;
        std::string current_node = h->nodes[0]->value;
        h->remove_min();

        int current_index = -1;
        for (int i = 0; i < g->vertex_count; i++) {
            if (g->vertices[i]->name == current_node) {
                current_index = i;
                break;
            }
        }

        if (current_index == -1 || visited[current_index]) {
            continue;
        }

        visited[current_index] = true;
        for (int i = 0; i < g->vertex_count; i++) {
            if (!visited[i] && g->is_adjacent_to(current_node, g->vertices[i]->name)) {
                int edge_weight = g->get_weight(current_node, g->vertices[i]->name);
                int new_distance = current_distance + edge_weight;

                if (new_distance < distances[i]) {
                    distances[i] = new_distance;
                    parents[i] = current_index;

                    bool node_found = false;
                    for (int j = 0; j < h->size; j++) {
                        if (h->nodes[j]->value == g->vertices[i]->name) {
                            h->replace_key(j + 1, new_distance);
                            node_found = true;
                            break;
                        }
                    }
                    if (!node_found) {
                        h->insert(new_distance, g->vertices[i]->name);
                    }
                }
            }
        }
    }

    if (distances[destinationIndex] == INF) {
        std::cout << "No path exists between " << source << " and " << destination << std::endl;
    } else {
        int path_length = 0;
        int current = destinationIndex;
        while (current != -1) {
            path[path_length++] = g->vertices[current]->name;
            current = parents[current];
        }

        for (int i = path_length - 1; i >= 0; i--) {
            std::cout << path[i];
            if (i > 0) {
                std::cout << " ";
            }
        }
        std::cout << std::endl;
    }
    delete[] distances;
    delete[] parents;
    delete[] visited;
    delete[] path;
}


void Dijkstra::get_fastest_distance(const std::string& source, const std::string& destination) {
    int INF = 1000000;  // max
    int* distances = new int[g->vertex_count];
    bool* visited = new bool[g->vertex_count];  // check vertex if visited or not

    for (int i = 0; i < g->vertex_count; i++) {
        distances[i] = INF;
        visited[i] = false;
    }

    int sourceIndex = -1, destinationIndex = -1;
    for (int i = 0; i < g->vertex_count; i++) { // set the source node
        if (g->vertices[i]->name == source) sourceIndex = i;
        if (g->vertices[i]->name == destination) destinationIndex = i;
    }

    if (sourceIndex == -1 || destinationIndex == -1) {
        std::cerr << "Source or destination not found in the graph." << std::endl;
        delete[] distances;
        delete[] visited;
        return;
    }

    distances[sourceIndex] = 0; // distance to itself
    h->insert(0, source);

    while(!h->empty()) { // dijkstra algorithm
        int current_distance = h->nodes[0]->key; // current distance = current minimal distance
        std::string current_node = h->nodes[0]->value;
        h->remove_min();

        int current_index = -1;
        for(int i = 0; i < g->vertex_count; i++) {
            if(g->vertices[i]->name == current_node) {
                current_index = i;
                break;
            }
        }

        if(current_index == -1 || visited[current_index]==true) {
            continue;
        }

        visited[current_index] = true;
        for (int i = 0; i < g->vertex_count; i++) {
            if (!visited[i] && g->is_adjacent_to(current_node, g->vertices[i]->name)) {
                int edge_weight = g->get_weight(current_node, g->vertices[i]->name);
                int new_distance = current_distance + edge_weight;

                if (new_distance < distances[i]) {
                    distances[i] = new_distance;
                    bool node_found = false;
                    for (int j = 0; j < h->size; j++) {  // 힙의 모든 노드 확인
                        if (h->nodes[j]->value == g->vertices[i]->name) {
                            h->replace_key(j+1, new_distance);  // 키 갱신
                            node_found = true;
                            break;
                        }
                    }
                    if (!node_found) {
                        h->insert(new_distance, g->vertices[i]->name);
                    }
                }
            }
        }
    }
    if(distances[destinationIndex] == INF) {
        std::cout << "No path exists between" << source << " and " << destination << std::endl;
    } else {
        std::cout << distances[destinationIndex] << "\n";
    }

    delete[] distances;
    delete[] visited;
}

Dijkstra::~Dijkstra() {
    delete h;
}