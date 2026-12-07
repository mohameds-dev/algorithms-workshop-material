#include <algorithm>
#include <cassert>
#include <queue>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

using namespace std;

void test_solution();

vector<int> findCutVerticesBaseline(
    int n, const vector<vector<int>>& adj, int source, int sink
) {
    auto canReach = [&](int blocked) {
        vector<bool> visited(n, false);
        visited[blocked] = true;
        visited[source] = true;

        vector<int> st = {source};
        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            if (u == sink) {
                return true;
            }
            for (int v : adj[u]) {
                if (!visited[v]) {
                    visited[v] = true;
                    st.push_back(v);
                }
            }
        }
        return false;
    };

    vector<int> cutVertices;
    for (int v = 0; v < n; ++v) {
        if (v == source || v == sink) {
            continue;
        }
        if (!canReach(v)) {
            cutVertices.push_back(v);
        }
    }
    return cutVertices;
}

vector<int> findCutVerticesToposort(
    int n, const vector<vector<int>>& adj, int source, int sink
) {
    vector<int> inDegree(n, 0);
    for (int u = 0; u < n; ++u) {
        for (int v : adj[u]) {
            ++inDegree[v];
        }
    }

    queue<int> q;
    for (int u = 0; u < n; ++u) {
        if (inDegree[u] == 0) {
            q.push(u);
        }
    }

    vector<int> topoOrder;
    topoOrder.reserve(n);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        topoOrder.push_back(u);
        for (int v : adj[u]) {
            if (--inDegree[v] == 0) {
                q.push(v);
            }
        }
    }

    vector<int> position(n);
    for (int idx = 0; idx < n; ++idx) {
        position[topoOrder[idx]] = idx + 1;
    }

    vector<int> cutVertices;
    int farthestNodeSeen = 1;

    for (int i = 1; i <= n; ++i) {
        int node = topoOrder[i - 1];
        if (i == farthestNodeSeen && node != source && node != sink) {
            cutVertices.push_back(node);
        }
        for (int neighbor : adj[node]) {
            farthestNodeSeen = max(farthestNodeSeen, position[neighbor]);
        }
    }

    return cutVertices;
}

int main() {
    test_solution();
    return 0;
}

void test_solution() {
    auto runCase = [](
        const vector<string>& names,
        const vector<pair<string, string>>& edges,
        const vector<string>& expected
    ) {
        int n = static_cast<int>(names.size());
        unordered_map<string, int> id;
        for (int i = 0; i < n; ++i) {
            id[names[i]] = i;
        }
        vector<vector<int>> adj(n);
        for (const auto& [u, v] : edges) {
            adj[id[u]].push_back(id[v]);
        }

        auto toNames = [&](const vector<int>& ids) {
            vector<string> out;
            out.reserve(ids.size());
            for (int v : ids) {
                out.push_back(names[v]);
            }
            return out;
        };

        assert(toNames(findCutVerticesBaseline(n, adj, id["s"], id["t"])) == expected);
        assert(toNames(findCutVerticesToposort(n, adj, id["s"], id["t"])) == expected);
    };

    // Workshop example graph
    runCase(
        {"s", "a", "b", "c", "d", "e", "f", "g", "t"},
        {
            {"s", "a"}, {"s", "b"}, {"a", "b"},
            {"b", "c"}, {"b", "d"},
            {"c", "e"}, {"d", "e"},
            {"e", "f"}, {"e", "g"},
            {"f", "t"}, {"g", "t"},
        },
        {"b", "e"}
    );

    // Straight chain
    runCase(
        {"s", "a", "b", "t"},
        {{"s", "a"}, {"a", "b"}, {"b", "t"}},
        {"a", "b"}
    );

    // Direct bypass edge s -> t
    runCase(
        {"s", "a", "b", "t"},
        {{"s", "a"}, {"a", "b"}, {"b", "t"}, {"s", "t"}},
        {}
    );

    // Pure parallel diamond
    runCase(
        {"s", "a", "b", "t"},
        {{"s", "a"}, {"s", "b"}, {"a", "t"}, {"b", "t"}},
        {}
    );

    // Two diamonds joined at m
    runCase(
        {"s", "a", "b", "m", "c", "d", "t"},
        {
            {"s", "a"}, {"s", "b"}, {"a", "m"}, {"b", "m"},
            {"m", "c"}, {"m", "d"}, {"c", "t"}, {"d", "t"},
        },
        {"m"}
    );
}
