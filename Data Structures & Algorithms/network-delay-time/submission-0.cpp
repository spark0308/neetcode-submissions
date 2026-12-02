class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        vector<vector<pair<int, int>>> adjList(n+1);

        for(auto time : times){
            adjList[time[0]].push_back({time[1], time[2]});
        }

        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> min_heap;

        vector<int> recTimes(n+1, INT_MAX);
        recTimes[k] = 0;
        min_heap.push({k, 0});

        while(!min_heap.empty()){
            pair<int, int> top = min_heap.top();
            min_heap.pop();

            int node = top.first;
            int recTime = top.second;

            for(auto nNode : adjList[node]){
                int desNode = nNode.first;
                int nodeTime = nNode.second;

                if(nodeTime + recTime < recTimes[desNode]){
                    recTimes[desNode] = nodeTime + recTime;
                    min_heap.push({desNode, recTimes[desNode]});
                }
            }
        }

        int ans = 0;
        for(int i=1; i<=n; i++){
            if(recTimes[i] == 0) continue;
            if(recTimes[i] == INT_MAX) return -1;
            if(recTimes[i] > ans) ans = recTimes[i];
        }

        return ans;
    }
};
