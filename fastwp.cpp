
#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <algorithm>

struct Node { // flatten using arena approach for BFS
    int children[256];
    int failure_link = 0;
    int token_id = -1;

    Node() {
        std::fill(std::begin(children), std::end(children), -1);
    }
};

class FastWordPiece {
private:
    std::vector<Node> arena;
    int unk_id = 100; // default to BERT [UNK] ID

public:
    FastWordPiece() {
        arena.emplace_back(); // root node alwaeys at index 0
    }

    // word nomalizer.. 
    std::string normalize(const std::string& text) {

        std::string clean;
        for (unsigned char c : text) {

            if (c >= 'A' && c <= 'Z') clean += (c + 32); 
            else clean += c;
        }
        return clean;
    }

    void insert(const std::string& word, int id) {
        
        int curr = 0; 
        for (unsigned char c : word) {

            if (arena[curr].children[c] == -1) {
                arena[curr].children[c] = arena.size();
                arena.emplace_back();
            }
            curr = arena[curr].children[c];
        }
        arena[curr].token_id = id;
    }

    // BFS Phase -- building failure links and pops.. 
    // using Aho-Corasick style failure link
    void build_state_machine() { // FSM differece to a normal Trie algo
        std::queue<int> q;
        
        // Root's immediate children fail back to root
        for (int i = 0; i < 256; ++i) {

            int child = arena[0].children[i];
            if (child != -1) {
                arena[child].failure_link = 0;
                q.push(child);
            } else {
                arena[0].children[i] = 0; // point nulls to root
            }
        }

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            for (int i = 0; i < 256; ++i) {
                int v = arena[u].children[i];
                if (v != -1 && v != 0) {
                    int f = arena[u].failure_link;
                    while (arena[f].children[i] == -1 && f != 0) {
                        f = arena[f].failure_link;
                    }
                    arena[v].failure_link = (arena[f].children[i] != -1) ? arena[f].children[i] : 0;
                    q.push(v);
                }
            }
        }
    }

    // 4. WordPiece Greedy Matcher
    // This implements the "Longest Match First" logic
    std::vector<int> tokenize_word(std::string word) {
        std::vector<int> output;
        bool is_first = true;
        size_t start = 0;

        while (start < word.size()) {
            int curr = 0;
            int last_id = -1;
            size_t end_pos = start;
            size_t longest_match_end = start;

            // Prepend ## logic conceptually
            std::string search_str = is_first ? word.substr(start) : "##" + word.substr(start);
            
            // Standard Greedy Search in the Trie
            int node = 0;
            for (size_t i = 0; i < search_str.size(); ++i) {
                unsigned char c = search_str[i];
                if (arena[node].children[c] != -1 && arena[node].children[c] != 0) {
                    node = arena[node].children[c];
                    if (arena[node].token_id != -1) {
                        last_id = arena[node].token_id;
                        longest_match_end = start + (is_first ? i + 1 : i - 1); 
                    }
                } else {
                    break;
                }
            }

            if (last_id != -1) {
                output.push_back(last_id);
                start = longest_match_end;
                is_first = false;
            } else {
                // word is uncknown-- [UNK]
                return {unk_id};
            }
        }
        return output;
    }
};

template<typename T>
void printVectors(const T& Vec) {
    std::cout << '[';
    for(size_t i=0; i<Vec.size(); ++i) {
        std::cout << Vec[i] << (i == Vec.size()-1 ? "" : ", ");
    }
    std::cout << "]" << std::endl;
}

int main() {
    
    FastWordPiece tokenizer;

    tokenizer.insert("smart", 12);
    tokenizer.insert("##ly", 13);
    tokenizer.insert("##ness", 14);
    
    tokenizer.build_state_machine();

    std::string text = "smartly";
    std::vector<int> ids = tokenizer.tokenize_word(text);

    printVectors(tokenizer.tokenize_word(text));
    printVectors(tokenizer.tokenize_word("ly"));


    return 0;
}