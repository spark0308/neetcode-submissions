class Solution {
    map<string, vector<string>> adjList;
    vector<string> ans;

    void insertReverseLex(std::vector<std::string>& vec, const std::string& val) {
        // Find the first element strictly smaller than 'val'
        auto pos = std::upper_bound(vec.begin(), vec.end(), val, std::greater<>());
        vec.insert(pos, val);
    }

    void dfs(string airport){
        while(!adjList[airport].empty()){
            string port = adjList[airport][adjList[airport].size()-1];
            adjList[airport].pop_back();
            dfs(port);
        }
        ans.push_back(airport);
    }

public:
    vector<string> findItinerary(vector<vector<string>>& tickets) {

        for(auto ticket : tickets){
            insertReverseLex(adjList[ticket[0]], ticket[1]);
        }

        // for(const auto& [key, value] : adjList){
        //     cout<<key<< "- ";
        //     for(auto ney : value){
        //         cout<<ney<<", ";
        //     }
        //     cout<<endl;
        // }

        dfs("JFK");

        reverse(ans.begin(), ans.end());
        return ans;
    }
};
