class DisjointSet {
    vector<int> parents;
    vector<int> ranks;
    public:
        DisjointSet(int n){
            ranks = vector<int>(n+1, 1);
            parents = vector<int>(n+1);
            for(int i=0; i<n+1; i++) parents[i] = i;
        }

        int findUP(int node){
            if(node == parents[node]) return node;

            return parents[node] = findUP(parents[node]);
        }

        void insertInDjs(int node1, int node2){
            int node1UP = findUP(node1);
            int node2UP = findUP(node2);

            if(ranks[node1UP] < ranks[node2UP]){
                parents[node1UP] = node2UP;
                ranks[node2UP] += ranks[node1UP];
            }
            else{
                parents[node2UP] = node1UP;
                ranks[node1UP] += ranks[node2UP];
            }
        }
};

class Solution {
public:
    vector<int> findRedundantConnection(vector<vector<int>>& edges) {
        int n = edges.size();
        DisjointSet djs(n);

        for(int i=0; i<n; i++){
            int node1 = edges[i][0];
            int node2 = edges[i][1];
            if(djs.findUP(node1) == djs.findUP(node2)) return edges[i];

            djs.insertInDjs(node1, node2);
        }

        return (n == 0) ? vector<int>() : edges[0];
    }
};
