from collections import defaultdict, deque


def find_cut_vertices_baseline(
    nodes: list[str], adj: dict[str, list[str]], source: str, sink: str
) -> list[str]:
    def can_reach(blocked: str) -> bool:
        visited = {blocked, source}
        stack = [source]
        while stack:
            u = stack.pop()
            if u == sink:
                return True
            for v in adj[u]:
                if v not in visited:
                    visited.add(v)
                    stack.append(v)
        return False

    cut_vertices = []
    for node in nodes:
        if node == source or node == sink:
            continue
        if not can_reach(node):
            cut_vertices.append(node)
    return cut_vertices


def find_cut_vertices_toposort(
    nodes: list[str], adj: dict[str, list[str]], source: str, sink: str
) -> list[str]:
    in_degree = {u: 0 for u in nodes}
    for u in nodes:
        for v in adj[u]:
            in_degree[v] += 1

    queue = deque([u for u in nodes if in_degree[u] == 0])
    topo_order = []
    while queue:
        u = queue.popleft()
        topo_order.append(u)
        for v in adj[u]:
            in_degree[v] -= 1
            if in_degree[v] == 0:
                queue.append(v)

    position = {node: idx for idx, node in enumerate(topo_order, start=1)}

    cut_vertices = []
    farthest_node_seen = 1

    for i, node in enumerate(topo_order, start=1):
        if i == farthest_node_seen and node != source and node != sink:
            cut_vertices.append(node)

        for neighbor in adj[node]:
            farthest_node_seen = max(farthest_node_seen, position[neighbor])

    return cut_vertices


def _build_adj(edges: list[tuple[str, str]]) -> dict[str, list[str]]:
    adj: dict[str, list[str]] = defaultdict(list)
    for u, v in edges:
        adj[u].append(v)
    return adj


def test_solution():
    # Workshop example graph
    nodes = ["s", "a", "b", "c", "d", "e", "f", "g", "t"]
    edges = [
        ("s", "a"), ("s", "b"), ("a", "b"),
        ("b", "c"), ("b", "d"),
        ("c", "e"), ("d", "e"),
        ("e", "f"), ("e", "g"),
        ("f", "t"), ("g", "t"),
    ]
    adj = _build_adj(edges)
    assert find_cut_vertices_baseline(nodes, adj, "s", "t") == ["b", "e"]
    assert find_cut_vertices_toposort(nodes, adj, "s", "t") == ["b", "e"]

    # Straight chain: every intermediate node is a cut vertex
    chain_nodes = ["s", "a", "b", "t"]
    chain_adj = _build_adj([("s", "a"), ("a", "b"), ("b", "t")])
    assert find_cut_vertices_baseline(chain_nodes, chain_adj, "s", "t") == ["a", "b"]
    assert find_cut_vertices_toposort(chain_nodes, chain_adj, "s", "t") == ["a", "b"]

    # Direct bypass edge s -> t: no cut vertices
    bypass_nodes = ["s", "a", "b", "t"]
    bypass_adj = _build_adj([
        ("s", "a"), ("a", "b"), ("b", "t"), ("s", "t"),
    ])
    assert find_cut_vertices_baseline(bypass_nodes, bypass_adj, "s", "t") == []
    assert find_cut_vertices_toposort(bypass_nodes, bypass_adj, "s", "t") == []

    # Pure parallel diamond: no cut vertices
    diamond_nodes = ["s", "a", "b", "t"]
    diamond_adj = _build_adj([
        ("s", "a"), ("s", "b"), ("a", "t"), ("b", "t"),
    ])
    assert find_cut_vertices_baseline(diamond_nodes, diamond_adj, "s", "t") == []
    assert find_cut_vertices_toposort(diamond_nodes, diamond_adj, "s", "t") == []

    # Two diamonds chained at m, plus an edge skipping a
    chained_nodes = ["s", "a", "b", "m", "c", "d", "t"]
    chained_adj = _build_adj([
        ("s", "a"), ("s", "b"), ("a", "m"), ("b", "m"),
        ("m", "c"), ("m", "d"), ("c", "t"), ("d", "t"),
    ])
    assert find_cut_vertices_baseline(chained_nodes, chained_adj, "s", "t") == ["m"]
    assert find_cut_vertices_toposort(chained_nodes, chained_adj, "s", "t") == ["m"]


if __name__ == "__main__":
    test_solution()
