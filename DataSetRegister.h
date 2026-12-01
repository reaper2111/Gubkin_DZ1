#pragma once
#include "DataSets.h"
#include <stack>

// Детерминированные графы с параметрами из таблицы финальной презентации.
inline std::stack<DataSet> GenerateDataSets() {
    std::stack<DataSet> tests;
    tests.push({"two paths", {4, {{0, 1, 3}, {0, 2, 4}, {1, 3, 3}, {2, 3, 4}}}, 0, 3, 7});
    tests.push({"no path", {4, {{0, 1, 5}, {2, 3, 6}}}, 0, 3, 0});
    tests.push({"classic six vertices", {6, {{0, 1, 16}, {0, 2, 13}, {1, 2, 10},
        {2, 1, 4}, {1, 3, 12}, {3, 2, 9}, {2, 4, 14}, {4, 3, 7},
        {3, 5, 20}, {4, 5, 4}}}, 0, 5, 23});

    Graph chain{300, {}};
    for (int v = 0; v < 299; ++v) chain.edges.push_back({v, v + 1, 100});
    tests.push({"long_chain", chain, 0, 299, 100});

    Graph paths{302, {}};
    for (int p = 0; p < 20; ++p) {
        // Два повторения 1..10; четыре ёмкости второго повторения уменьшены на 1.
        int capacity = 1 + p % 10 - (p >= 11 && p <= 14 ? 1 : 0);
        int prev = 0;
        for (int j = 0; j < 15; ++j) {
            int v = 1 + p * 15 + j;
            paths.edges.push_back({prev, v, capacity});
            prev = v;
        }
        paths.edges.push_back({prev, 301, capacity});
    }
    tests.push({"parallel_paths", paths, 0, 301, 106});

    Graph sparse{350, {}};
    for (int v = 0; v < 349; ++v) sparse.edges.push_back({v, v + 1, 14});
    for (int jump = 2; sparse.edges.size() < 750; ++jump)
        for (int v = 1; v + jump < 349 && sparse.edges.size() < 750; ++v)
            sparse.edges.push_back({v, v + jump, 14});
    tests.push({"sparse_network", sparse, 0, 349, 14});

    Graph layered{242, {}};
    for (int j = 0; j < 40; ++j) {
        int capacity = 72 + (j < 11 ? 1 : 0);
        layered.edges.push_back({0, 1 + j, capacity});
        layered.edges.push_back({201 + j, 241, capacity});
    }
    // Шесть слоёв по 40 вершин. Сначала 40 независимых сквозных путей.
    for (int layer = 0; layer < 5; ++layer)
        for (int j = 0; j < 40; ++j)
            layered.edges.push_back({1 + layer * 40 + j, 1 + (layer + 1) * 40 + j, 100});
    // Дополнительные связи только между соседними слоями, без повторов.
    for (int shift = 1; layered.edges.size() < 6360; ++shift)
        for (int layer = 0; layer < 5 && layered.edges.size() < 6360; ++layer)
            for (int j = 0; j < 40 && layered.edges.size() < 6360; ++j)
                layered.edges.push_back({1 + layer * 40 + j,
                    1 + (layer + 1) * 40 + (j + shift) % 40, 100});
    tests.push({"layered_network", layered, 0, 241, 2891});

    Graph dense{160, {}};
    for (int v = 1; v <= 158; ++v) {
        int capacity = 3 + (v <= 17 ? 1 : 0);
        dense.edges.push_back({0, v, capacity});
        dense.edges.push_back({v, 159, capacity});
    }
    for (int shift = 1; dense.edges.size() < 8500; ++shift)
        for (int v = 1; v <= 158 && dense.edges.size() < 8500; ++v) {
            int u = 1 + (v - 1 + shift) % 158;
            dense.edges.push_back({v, u, 1 + (v * 17 + u * 13) % 100});
        }
    tests.push({"dense_network", dense, 0, 159, 491});

    // Кольцо
    tests.push({"ring", {4, {
        {0, 1, 7}, {1, 2, 5},
        {2, 3, 6}, {3, 0, 9}
    }}, 0, 3, 5});

    // Путь с петлями
    tests.push({"self_loops", {3, {
        {0, 1, 7}, {1, 2, 5},
        {0, 0, 100}, {1, 1, 100}, {2, 2, 100}
    }}, 0, 2, 5});
    return tests;
}
