#include <bits/stdc++.h>
using namespace std;

struct Art {
    string name;
    int comm;
};

vector<string> topArticles(int limit) {
    vector<Art> arts;
    int page = 1;
    int totalPages = 1;
    
    while(page <= totalPages) {
        string cmd = "curl -s https://jsonmock.hackerrank.com/api/articles?page=" + to_string(page);
        FILE* fp = popen(cmd.c_str(), "r");
        if(!fp) {
            page++; 
            continue;
        }
        
        string json;
        char buf[2048];
        while(fgets(buf, sizeof(buf), fp)) json += buf;
        pclose(fp);
        
        if(page == 1) {
            size_t pos = json.find("\"total_pages\":");
            if(pos != string::npos) {
                totalPages = stoi(json.substr(pos + 14, 5));
            }
        }
        
        size_t pos = 0;
        while((pos = json.find("\"title\"", pos)) != string::npos) {
            string title = "", story = "";
            int comments = 0;
            
            size_t s = json.find(":", pos) + 2;
            size_t e = json.find("\"", s);
            if(e != string::npos) title = json.substr(s, e-s);
            
            size_t sp = json.find("\"story_title\"", pos);
            if(sp != string::npos) {
                size_t ss = json.find(":", sp) + 2;
                size_t se = json.find("\"", ss);
                if(se != string::npos) story = json.substr(ss, se-ss);
            }
            
            size_t cp = json.find("\"num_comments\"", pos);
            if(cp != string::npos) {
                size_t cs = json.find(":", cp) + 1;
                string num = "";
                while(isdigit(json[cs])) {
                    num += json[cs++];
                }
                if(!num.empty()) comments = stoi(num);
            }
            
            string finalName = (title != "" && title != "null") ? title : story;
            if(finalName != "" && finalName != "null") {
                arts.push_back({finalName, comments});
            }
            pos = e;
        }
        page++;
    }
    
    sort(arts.begin(), arts.end(), [](Art a, Art b){
        if(a.comm != b.comm) return a.comm > b.comm;
        return a.name > b.name;
    });
    
    vector<string> result;
    for(int i = 0; i < limit && i < (int)arts.size(); i++) {
        result.push_back(arts[i].name);
    }
    return result;
}

int main() {
    vector<string> ans = topArticles(2);
    for(string s : ans) cout << s << endl;
    return 0;
}