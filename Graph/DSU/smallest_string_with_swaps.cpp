class Solution {
public:
   
    vector<int>rank;
    vector<int>parent;

    int find(int x){
          
          if(parent[x] == x) return x;

          return parent[x] = find(parent[x]);
    }

    void Union(int x,int y){
          
          int x_parent = find(x);
          int y_parent = find(y);

          if(x_parent == y_parent) return ;

          if(rank[x_parent] > rank[y_parent]){
              parent[y_parent] = x_parent;
          }
          else if(rank[y_parent] > rank[x_parent]){
               parent[x_parent] = y_parent;
          }
          else{
              
               parent[y_parent] = x_parent;
               rank[x_parent] += 1;
          }
    }
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        
          int n = s.length();
          parent.assign(n,0);
          rank.assign(n,0);

          for(int i = 0;i < n; i++){
               parent[i] = i;
          }

          for(int i = 0;i < pairs.size(); i++){
              
                int x = pairs[i][0];
                int y = pairs[i][1];

                Union(x,y);
          }

          unordered_map<int,vector<int>>mpp;

          for(int i = 0;i < n; i++){
              
                int parent = find(i);
                mpp[parent].push_back(i);
          }

          for(auto& [root,indices]:mpp){
              
                 string str;
                 
                 for(int idx:indices){
                      
                      str += s[idx];
                 }

                 sort(str.begin(),str.end());

                 for(int i = 0;i<indices.size(); i++){
                        
                        int index = indices[i];
                        s[index] = str[i];
                 }
          }

          return s;
    }
};