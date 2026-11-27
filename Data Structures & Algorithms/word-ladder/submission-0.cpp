class Solution {
public:
    int ladderLength(string beginWord, string endWord, vector<string>& wordList) {
        if(wordList.size() == 0) return 0;
        if(beginWord == endWord) return 0;

        int m = beginWord.size();
        int n = wordList.size();

        map<string, unordered_set<string>> mp;
        map<string, bool> visited;
        for(auto word : wordList){
            mp[word] = unordered_set<string>();
            visited[word] = false;
        }

        for(auto word : wordList){
            for(int i=0; i<m; i++){
                for(int j = 0; j <= 26; j++){
                    char replaceLetter = 'a' + j;
                    string newWord = word.substr(0, i) + replaceLetter + word.substr(i+1);
                    if(mp.contains(newWord)) mp[word].insert(newWord);
                }
            }
        }

        queue<pair<string, int>> q;
        for(int i=0; i<m; i++){
                for(int j = 0; j <= 26; j++){
                    char replaceLetter = 'a' + j;
                    string newWord = beginWord.substr(0, i) + replaceLetter + beginWord.substr(i+1);
                    if(mp.contains(newWord)) q.push({newWord, 1});
                }
            }

        // for(auto word : wordList){
        //     cout<<word<<"  ->  ";
        //     for(auto neigh : mp[word]) cout<<neigh<<" ,";
        //     cout<<endl;
        // }

        while(!q.empty()){
            string word = q.front().first;
            int depth = q.front().second;
            q.pop();

            if(visited[word]) continue;

            visited[word] = true;

            if(word == endWord) return depth + 1;

            for(auto neigh : mp[word]){
                q.push({neigh, depth + 1});
            }
        }

        return 0;
    }
};
