// CSE 101 Programming Assignment: Six Degrees of Kevin Bacon
// Name: Antony Bitar
// CruzID: 2075471
//
// Implement every function declared in graph.h. You may add your own helper
// functions, but mark them static. Do not use std::queue, std::deque, or
// std::priority_queue: use your own Queue from queue.h.
#include "graph.h"
#include "queue.h"

// ---------------------------------------------------------------------------
// Part 2: building the graph (Section 4)
// ---------------------------------------------------------------------------

int addActor(Graph& g, const std::string& name) {
    auto it = g.actorId.find(name);

    if (it != g.actorId.end()) {
        return it->second;
    }

    int id = static_cast<int>(g.actorName.size());

    g.actorName.push_back(name);
    g.actorId[name] = id;
    g.adj.push_back(std::vector<Edge>());

    return id;
}

int findActor(const Graph& g, const std::string& name) {
    auto it = g.actorId.find(name);
    
    if (it == g.actorId.end()) {
        return -1;
    }
    
    return it->second;
}

void addMovie(Graph& g, const std::string& title, const std::vector<int>& cast) {
    int movie = static_cast<int>(g.movieTitle.size());
    int size = static_cast<int>(cast.size());

    g.movieTitle.push_back(title);

    for (int i = 0; i < size; i++) {
        for (int j = i + 1; j < size; j++) {
            int a = cast[i];
            int b = cast[j];

            if (a != b) {
                g.adj[a].push_back(Edge{ b, movie });
                g.adj[b].push_back(Edge{ a, movie });
            }
        }
    }
}

int costars(const Graph& g, int actor) {
    std::vector<bool> seen(g.actorName.size(), false);
    int count = 0;

    for (const Edge& edge : g.adj[actor]) {
        if (!seen[edge.actor]) {
            seen[edge.actor] = true;
            count++;
        }
    }

    return count;
}

int common(const Graph& g, int a, int b) {
    std::vector<bool> neighbors(g.actorName.size(), false);

    for (const Edge& edge : g.adj[a]) {
        neighbors[edge.actor] = true;
    }

    int count = 0;

    for (const Edge& edge : g.adj[b]) {
        int actor = edge.actor;

        if (actor != a && actor != b && neighbors[actor]) {
            count++;

            // count each shared neighbor only once
            neighbors[actor] = false;
        }
    }

    return count;
}

// ---------------------------------------------------------------------------
// Part 3: shortest paths (Section 5)
// ---------------------------------------------------------------------------

void bfs(const Graph& g, int source, int blocked, int maxDist,
         std::vector<int>& dist, std::vector<Edge>& parent) {
    int size = static_cast<int>(g.actorName.size());

    dist.assign(size, -1);
    parent.assign(size, Edge{ -1, -1 });

    if (source == blocked) {
        return;
    }

    Queue q;
    dist[source] = 0;
    enqueue(q, source);

    while (!isEmpty(q)) {
        int u = dequeue(q);

        if (maxDist != -1 && dist[u] >= maxDist) {
            continue;
        }

        for (const Edge& edge : g.adj[u]) {
            int v = edge.actor;

            if (v == blocked || dist[v] != -1) {
                continue;
            }

            dist[v] = dist[u] + 1;
            parent[v] = Edge{ u, edge.movie };
            enqueue(q, v);
        }
    }
}

std::string formatPath(const Graph& g, int source, int target, 
    const std::vector<Edge>& parent) {
    std::vector<int> path;
    int actor = target;

    //follow parents back to source
    while (actor != source) {
        path.push_back(actor);
        actor = parent[actor].actor;
    }

    std::string result = g.actorName[source];

    //append hops in forward order
    for (int i = static_cast<int>(path.size()) - 1; i >= 0; i--) {
        int next = path[i];
        int movie = parent[next].movie;

        result += " -(";
        result += g.movieTitle[movie];
        result += ")- ";
        result += g.actorName[next];
    }

    return result;
}


// ---------------------------------------------------------------------------
// Part 4: one BFS, different questions (Section 6)
// ---------------------------------------------------------------------------

int within(const Graph& g, int actor, int k) {
    if (k <= 0) {
        return 0;
    }
    std::vector<int> dist;
    std::vector<Edge> parent;
    bfs(g, actor, -1, k, dist, parent);

    int count = 0;

    for (int distance : dist) {
        if (distance >= 1 && distance <= k) {
            count++;
        }
    }
    return count;
}

int farthest(const Graph& g, int actor) {
    std::vector<int> dist;
    std::vector<Edge> parent;
    bfs(g, actor, -1, -1, dist, parent);

    int largest = 0;

    for (int distance : dist) {
        if (distance > largest) {
            largest = distance;
        }
    }

    return largest;
}

int avoid(const Graph& g, int a, int b, int blocked) {
    if (a == blocked || b == blocked) {
        return -1;
    }

    std::vector<int> dist;
    std::vector<Edge> parent;
    bfs(g, a, blocked, -1, dist, parent);

    return dist[b];
}

// ---------------------------------------------------------------------------
// Part 5: new BFS techniques (Section 7)
// ---------------------------------------------------------------------------

int countShortestPaths(const Graph& g, int a, int b) {
    if (a == b) {
        return 1;
    }

    const int mod = 1000000007;
    int size = static_cast<int>(g.actorName.size());

    std::vector<int> dist(size, -1);
    std::vector<int> ways(size, 0);
    std::vector<int> seen(size, -1);

    Queue q;
    dist[a] = 0;
    ways[a] = 1;
    enqueue(q, a);

    while (!isEmpty(q)) {
        int u = dequeue(q);

        for (const Edge& edge : g.adj[u]) {
            int v = edge.actor;

            // process each neighbor of u only once
            if (seen[v] == u) {
                continue;
            }
            seen[v] = u;

            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                enqueue(q, v);
            }

            if (dist[v] == dist[u] + 1) {
                ways[v] = (ways[v] + ways[u]) % mod;
            }
        }
    }

    return ways[b];
}

int meet(const Graph& g, int a, int b) {
    if (a == b) {
        return 1;
    }

    std::vector<int> distA;
    std::vector<int> distB;
    std::vector<Edge> parent;

    bfs(g, a, -1, -1, distA, parent);

    if (distA[b] == -1) {
        return 0;
    }

    bfs(g, b, -1, -1, distB, parent);

    int count = 0;
    int size = static_cast<int>(g.actorName.size());

    for (int actor = 0; actor < size; actor++) {
        if (distA[actor] != -1 && distB[actor] != -1 &&
            distA[actor] + distB[actor] == distA[b]) {
            count++;
        }
    }

    return count;
}
