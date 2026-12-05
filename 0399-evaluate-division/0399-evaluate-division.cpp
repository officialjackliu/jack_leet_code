class Solution {
public:
    double product_calc(string& current, string& target, unordered_map<string, vector<pair<string, double>>>& adj, set<string>& visited) {
        if (current == target) {
            return 1.0000;
        }
        
        for (const auto& pair: adj[current]) {
            string dividend = pair.first; 
            double edge_weight = pair.second; 
            if (find(visited.begin(), visited.end(), dividend) == visited.end()) {
                visited.insert(dividend);
                double result = product_calc(dividend, target, adj, visited);
                // back trace to find total product 
                if (result != -1.000) {
                    return edge_weight * result;
                }
            }
        }

        return -1.0000;
    }
    // use same data structure in 1466
    vector<double> calcEquation(vector<vector<string>>& equations,
                                vector<double>& values,
                                vector<vector<string>>& queries) {
        vector<double> results;
        // build adjacency list: adj[node] = {neighbor, quotient}   node
        // (dividend) / neighbor (divisor) at i = values[i] (quotient)
        unordered_map<string, vector<pair<string, double>>> adj(equations.size());
        set<string> vars;
        for (int i = 0; i < equations.size(); i++) {
            string dividend = equations[i][0];
            string divisor = equations[i][1];
            double quotient = values[i];
            adj[dividend].push_back({divisor, quotient});
            // adj[dividend].push_back({dividend, 1});
            adj[divisor].push_back({dividend, 1 / quotient});
            vars.insert(dividend);
            vars.insert(divisor);
        }
        double product = 1.000;
        for (const auto& query : queries) {
            string dividend = query[0];
            string divisor = query[1];
            // variables in queries that never appear in equations are -1 by
            // default skip those queries
            if (vars.contains(dividend) == false ||
                vars.contains(divisor) == false) {
                results.push_back(-1.00);
                continue;
            }
            // traverse from dividend to divisor, write a dfs wrapper function?
            set<string> visited;
            results.push_back(product_calc(dividend,divisor,adj, visited));
        }
        return results;
    }
};

/*

class Solution {
    // 1. The DFS Helper Function
    double dfs(const string& current, const string& target,
unordered_set<string>& visited, unordered_map<string, vector<pair<string,
double>>>& adj) {

        // Base Case: We found the target variable!
        // We return 1.0 so it doesn't alter the multiplication chain as it
bubbles back up. if (current == target) { return 1.0;
        }

        // Mark the current node as visited so we don't get trapped in an
infinite loop (e.g., a -> b -> a) visited.insert(current);

        // Check all neighbors (denominators) of the current variable
        for (const auto& neighbor_pair : adj[current]) {
            string next_node = neighbor_pair.first;
            double edge_weight = neighbor_pair.second;

            // Only travel to unvisited nodes
            if (visited.find(next_node) == visited.end()) {

                // Recursively search down this path
                double result = dfs(next_node, target, visited, adj);

                // If the result is NOT -1.0, it means this path successfully
hit the target! if (result != -1.0) {
                    // Multiply the edge weight by the result and pass it back
up the chain return result * edge_weight;
                }
            }
        }

        // If we checked every single neighbor and none of them reached the
target, this path is a dead end. return -1.0;
    }

public:
    vector<double> calcEquation(vector<vector<string>>& equations,
vector<double>& values, vector<vector<string>>& queries) { unordered_map<string,
vector<pair<string, double>>> adj; unordered_set<string> vars;

        // (Your existing graph-building code goes here)

        vector<double> results;

        for (const auto& query : queries) {
            string dividend = query[0];
            string divisor = query[1];

            // If either variable doesn't exist in our graph, it's an automatic
-1.0 if (vars.find(dividend) == vars.end() || vars.find(divisor) == vars.end())
{ results.push_back(-1.0); continue;
            }

            // Reset the visited set for EVERY brand new query
            unordered_set<string> visited;

            // Fire off the DFS starting at the dividend and looking for the
divisor results.push_back(dfs(dividend, divisor, visited, adj));
        }

        return results;
    }
};

*/