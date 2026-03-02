#include <iostream>
#include "graph.h" // 가정: Graph 클래스의 구현이 헤더 파일로 제공됨
#include "dijkstra.h" // 가정: Dijkstra 클래스의 구현이 제공됨

int main() {
    // Task 1: Test Graph Implementation
    std::cout << "========================\n";
    std::cout << "Task 1: Test Graph Implementation\n";
    std::cout << "========================\n";
    Graph graph;

    // Testing Empty Graph
    std::cout << "\nTesting Empty Graph: \n";
    graph.print_graph();
    std::cout << "--- Expected Output ---\n";
    std::cout << "Vertices: \nEdges: \n\n";

    // Adding vertices and edges
    graph.insert_edge("MomsTouch", "KimbapHeaven", 5);
    graph.insert_edge("KimbapHeaven", "Dorm", 3);
    graph.insert_edge("MomsTouch", "Dorm", 10);
    graph.insert_edge("Dorm", "Library", 4);
    graph.insert_edge("Library", "Cafeteria", 2);
    graph.insert_edge("Cafeteria", "Gym", 7);
    graph.insert_edge("Dorm", "Gym", 8);
    graph.insert_edge("Park", "Station", 6);
    graph.insert_edge("Gym", "Park", 5);
    graph.insert_edge("Station", "BusStop", 3);
    graph.insert_edge("BusStop", "Supermarket", 4);
    graph.insert_edge("Supermarket", "Mall", 5);
    graph.insert_edge("Mall", "Office", 7);
    graph.insert_edge("Library", "Supermarket", 6);

    std::cout << "\nGraph after adding vertices and edges:\n";
    graph.print_graph();
    std::cout << "--- Expected Output ---\n";
    std::cout << "Library Supermarket 6\nMall Office 7\nSupermarket Mall 5\nBusStop Supermarket 4\nStation BusStop 3\nGym Park 5\nPark Station 6\nDorm Gym 8\nCafeteria Gym 7\nLibrary Cafeteria 2\nDorm Library 4\nMomsTouch Dorm 10\nKimbapHeaven Dorm 3\nMomsTouch KimbapHeaven 5\n\n";

    // Task 2: Test adjacency
    std::cout << "========================\n";
    std::cout << "Task 2: Test Adjacency\n";
    std::cout << "========================\n";
    std::cout << "\nIs MomsTouch adjacent to KimbapHeaven? " 
              << (graph.is_adjacent_to("MomsTouch", "KimbapHeaven") ? "Yes" : "No") << "\n";
    std::cout << "--- Expected Output ---\n";
    std::cout << "Yes\n\n";

    std::cout << "\nIs Library adjacent to Gym? " 
              << (graph.is_adjacent_to("Library", "Gym") ? "Yes" : "No") << "\n";
    std::cout << "--- Expected Output ---\n";
    std::cout << "No\n\n";

    // Task 3: Test Dijkstra's algorithm
    std::cout << "========================\n";
    std::cout << "Task 3: Test Dijkstra's Algorithm\n";
    std::cout << "========================\n";
    Graph graph2;
    graph2.insert_edge("MomsTouch", "KimbapHeaven", 2);
    graph2.insert_edge("MomsTouch", "Dorm", 5);
    graph2.insert_edge("KimbapHeaven", "Dorm", 1);
    graph2.insert_edge("KimbapHeaven", "GamakLake", 2);
    graph2.insert_edge("Dorm", "GamakLake", 3);
    graph2.insert_edge("Dorm", "Library", 1);
    graph2.insert_edge("GamakLake", "Library", 2);
    graph2.insert_edge("Library", "Supermarket", 6);

    Dijkstra dijkstra(&graph2);

    // Testing shortest paths
    std::cout << "\nFastest path from GamakLake to MomsTouch:\n";
    dijkstra.get_fastest_path("GamakLake", "MomsTouch");
    std::cout << "--- Expected Output ---\n";
    std::cout << "GamakLake KimbapHeaven MomsTouch\n\n";

    std::cout << "\nFastest distance from GamakLake to MomsTouch:\n";
    dijkstra.get_fastest_distance("GamakLake", "MomsTouch");
    std::cout << "--- Expected Output ---\n";
    std::cout << "4\n\n";

    std::cout << "\nFastest path from Dorm to Library:\n";
    dijkstra.get_fastest_path("Dorm", "Library");
    std::cout << "--- Expected Output ---\n";
    std::cout << "Dorm Library\n\n";

    std::cout << "\nFastest distance from Dorm to Library:\n";
    dijkstra.get_fastest_distance("Dorm", "Library");
    std::cout << "--- Expected Output ---\n";
    std::cout << "1\n\n";

    std::cout << "\nFastest path from MomsTouch to GamakLake:\n";
    dijkstra.get_fastest_path("MomsTouch", "GamakLake");
    std::cout << "--- Expected Output ---\n";
    std::cout << "MomsTouch KimbapHeaven GamakLake\n\n";

    std::cout << "\nFastest distance from MomsTouch to GamakLake:\n";
    dijkstra.get_fastest_distance("MomsTouch", "GamakLake");
    std::cout << "--- Expected Output ---\n";
    std::cout << "4\n\n";

    std::cout << "\nFastest path from MomsTouch to Supermarket:\n";
    dijkstra.get_fastest_path("MomsTouch", "Supermarket");
    std::cout << "--- Expected Output ---\n";
    std::cout << "MomsTouch Dorm Library Supermarket\n\n";

    std::cout << "\nFastest distance from MomsTouch to Supermarket:\n";
    dijkstra.get_fastest_distance("MomsTouch", "Supermarket");
    std::cout << "--- Expected Output ---\n";
    std::cout << "12\n\n";

    // Task 4: Test edge deletion
    std::cout << "========================\n";
    std::cout << "Task 4: Test Edge Deletion\n";
    std::cout << "========================\n";
    graph.erase_edge("MomsTouch", "KimbapHeaven");
    std::cout << "\nGraph after erasing edge between MomsTouch and KimbapHeaven:\n";
    graph.print_graph();
    std::cout << "--- Expected Output ---\n";
    std::cout << "Library Supermarket 6\nMall Office 7\nSupermarket Mall 5\nBusStop Supermarket 4\nStation BusStop 3\nGym Park 5\nPark Station 6\nDorm Gym 8\nCafeteria Gym 7\nLibrary Cafeteria 2\nDorm Library 4\nMomsTouch Dorm 10\nKimbapHeaven Dorm 3\n\n";

    // Task 5: Test Dijkstra's algorithm
    std::cout << "\nTesting Dijkstra's algorithm:\n";
    Graph graph7;
    graph7.insert_edge("MomsTouch", "KimbapHeaven", 2);
    graph7.insert_edge("MomsTouch", "Dorm", 5);
    graph7.insert_edge("KimbapHeaven", "Dorm", 1);
    graph7.insert_edge("KimbapHeaven", "GamakLake", 2);
    graph7.insert_edge("Dorm", "GamakLake", 3);
    graph7.insert_edge("Dorm", "Library", 1);
    graph7.insert_edge("GamakLake", "Library", 2);

    Dijkstra dijkstra1(&graph7);
    // While you are at MomsTouch, you discover that the cat is in the library!
    std::cout << "Fastest path from GamakLake to Library:\n";
    dijkstra1.get_fastest_path("GamakLake", "Library");
    std::cout << "Fastest distance from GamakLake to Library:\n";
    dijkstra1.get_fastest_distance("GamakLake", "Library");
    std::cout << "Fastest path from GamakLake to KimbapHeaven:\n";
    dijkstra1.get_fastest_path("GamakLake", "KimbapHeaven");
    std::cout << "Fastest distance from GamakLake to KimbapHeaven:\n";
    dijkstra1.get_fastest_distance("GamakLake", "KimbapHeaven");
    std::cout << "Fastest path from GamakLake to Dorm:\n";
    dijkstra1.get_fastest_path("GamakLake", "Dorm");
    std::cout << "Fastest distance from GamakLake to Dorm:\n";
    dijkstra1.get_fastest_distance("GamakLake", "Dorm");
    std::cout << "Fastest path from GamakLake to GamakLake:\n";
    dijkstra1.get_fastest_path("GamakLake", "GamakLake");
    std::cout << "Fastest distance from GamakLake to GamakLake:\n";
    dijkstra1.get_fastest_distance("GamakLake", "GamakLake");
    std::cout << "Fastest path from Library to KimbapHeaven:\n";
    dijkstra1.get_fastest_path("Library", "KimbapHeaven");
    std::cout << "Fastest distance from Library to KimbapHeaven:\n";
    dijkstra1.get_fastest_distance("Library", "KimbapHeaven");
    std::cout << "Fastest path from KimbapHeaven to Dorm:\n";
    dijkstra1.get_fastest_path("KimbapHeaven", "Dorm");
    std::cout << "Fastest distance from KimbapHeaven to Dorm:\n";
    dijkstra1.get_fastest_distance("KimbapHeaven", "Dorm");
    std::cout << "Fastest path from Dorm to Library:\n";
    dijkstra1.get_fastest_path("Dorm", "Library");
    std::cout << "Fastest distance from Dorm to Library:\n";
    dijkstra1.get_fastest_distance("Dorm", "Library");

    // Task 6: Test Dijkstra's algorithm 2
    std::cout << "\nTesting Dijkstra's algorithm:\n";
    Graph graph8;
    graph8.insert_edge("SFO", "BOS", 2704);
    graph8.insert_edge("SFO", "LAX", 337);
    graph8.insert_edge("LAX", "DFW", 1235);
    graph8.insert_edge("SFO", "DFW", 1464);
    graph8.insert_edge("SFO", "ORD", 1846);
    graph8.insert_edge("DFW", "ORD", 802);
    graph8.insert_edge("LAX", "MIA", 2342);
    graph8.insert_edge("DFW", "MIA", 1121);
    graph8.insert_edge("BWI", "MIA", 946);
    graph8.insert_edge("JFK", "MIA", 1090);
    graph8.insert_edge("JFK", "BWI", 184);
    graph8.insert_edge("DFW", "JFK", 1391);
    graph8.insert_edge("ORD", "BWI", 621);
    graph8.insert_edge("ORD", "JFK", 740);
    graph8.insert_edge("BOS", "MIA", 1258);
    graph8.insert_edge("JFK", "PVD", 144);
    graph8.insert_edge("JFK", "BOS", 187);
    graph8.insert_edge("ORD", "PVD", 849);
    graph8.insert_edge("ORD", "BOS", 867);

    Dijkstra dijkstra2(&graph8);
    // While you are at MomsTouch, you discover that the cat is in the library!
    std::cout << "BWI:";
    dijkstra2.get_fastest_distance("BWI", "BWI");
    std::cout << "BOS:";
    dijkstra2.get_fastest_distance("BWI", "BOS");
    std::cout << "PVD:";
    dijkstra2.get_fastest_distance("BWI", "PVD");
    std::cout << "JFK:";
    dijkstra2.get_fastest_distance("BWI", "JFK");
    std::cout << "ORD:";
    dijkstra2.get_fastest_distance("BWI", "ORD");
    std::cout << "MIA:";
    dijkstra2.get_fastest_distance("BWI", "MIA");
    std::cout << "DFW:";
    dijkstra2.get_fastest_distance("BWI", "DFW");
    std::cout << "SFO:";
    dijkstra2.get_fastest_distance("BWI", "SFO");
    std::cout << "LAX:";
    dijkstra2.get_fastest_distance("BWI", "LAX");
    return 0;
}
