/* add whatever you want*/
#include "graph.h"

Graph::Graph() {

}

void Graph::insert_vertex(const std::string& place) {
    for(int i = 0; i < vertex_count; i++) {
        if(vertices[i]->name == place) {
            std::cerr << "Error : There is already same vertex." << std::endl;
            return;
            // duplicated
        }
    }
    //std::cout << "inserting..." << std::endl;
    Vertex* v = new Vertex;
    v->name = place;
    vertices[vertex_count] = v;
    vertex_count++;
}

void Graph::insert_edge(const std::string& v, const std::string& w, int distance) {
    Edge* e = new Edge;
    e->weight = distance;

    Vertex* v1 = nullptr;
    for (int i = 0; i < vertex_count; i++) {
        if (vertices[i]->name == v) {
            v1 = vertices[i];
            break;
        }
    }
    if (v1 == nullptr) {
        v1 = new Vertex;
        v1->name = v;
        vertices[vertex_count] = v1;
        vertex_count++;
    }

    Vertex* v2 = nullptr;
    for (int i = 0; i < vertex_count; i++) {
        if (vertices[i]->name == w) {
            v2 = vertices[i];
            break;
        }
    }
    if (v2 == nullptr) {
        v2 = new Vertex;
        v2->name = w;
        vertices[vertex_count] = v2;
        vertex_count++;
    }

    e->first = v1;
    e->second = v2;

    edges[edge_count] = e;
    edge_count++;

    //std::cout << "adding " << e->first->name << " " << e->second->name << " " << e->weight << std::endl;
}


void Graph::erase_vertex(const std::string& place) {
    Vertex* target = nullptr;
    for(int i = 0; i < vertex_count-1; i++) {
        if(vertices[i]->name == place) {
            target = vertices[i];
            for(int j = i; j < vertex_count; j++) {
                vertices[j] = vertices[j+1];
            }
            vertices[vertex_count-1] = nullptr;
            vertex_count--;
            break;
        }
    }
    if(target != nullptr) {
        for(int i = 0; i < edge_count; i++) {
            if((edges[i]->first == target) || (edges[i]->second == target)) {
                erase_edge(edges[i]->first->name,edges[i]->second->name);
            }
        }
        delete target;
    } else {
        std::cerr << "Error : There is no such vertex." << std::endl;
        return;
    }

    //std::cout << vertex_count << std::endl;
    //std::cout << edge_count << std:: endl;
}

void Graph::erase_edge(const std::string& v, const std::string& w) {
    Edge* target = nullptr;
    for(int i = 0; i < edge_count; i++) {
        if( ((edges[i]->first->name == v) && (edges[i]->second->name == w)) || ((edges[i]->first->name == w) && (edges[i]->second->name == v)) ) {
            target = edges[i];
            for(int j = i; j < edge_count; j++) {
                edges[j] = edges[j+1];
            }
            edges[edge_count-1] = nullptr;
            edge_count--;
        }
    }
    if(target != nullptr) {
        delete target;
    } else {
        std::cerr << "Error : There is no such vertex." << std::endl;
        return;
    }
}

bool Graph::is_adjacent_to(const std::string& v, const std::string& w) const {
    for(int i = 0; i < edge_count; i++) {
        if( ((edges[i]->first->name == v) && (edges[i]->second->name == w)) || ((edges[i]->first->name == w) && (edges[i]->second->name == v)) ) {
            return true;
        }
    }
    return false;
}


void Graph::print_graph() const {
    for(int i = 0; i < edge_count; i++) {
        std::cout << edges[i]->first->name << " " << edges[i]->second->name << " " << edges[i]->weight << std::endl;
    }
}

int Graph::get_weight(const std::string& v, const std::string& w) {
    //std::cout << edge_count << std::endl;
    for(int i = 0; i < edge_count; i++) {
        if( ((edges[i]->first->name == v) && (edges[i]->second->name == w)) || ((edges[i]->first->name == w) && (edges[i]->second->name == v)) ) {
            return edges[i]->weight;
        }
    }
    return 0;
}

Graph::~Graph() {
    for(int i = 0; i < vertex_count; i++) {
        delete vertices[i];
    }
    for(int i = 0; i < edge_count; i++) {
        delete edges[i];
    }

}
