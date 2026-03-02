
// implementing fast-worpiece tokenization
#include <iostream>

/*

implent Trie algorithm
*/

class Trie {
    public:
        // Trie* children[26]; // an array of 26 pointers to Trie
        Trie* children[256]; // an array of 256 pointers to Trie for the bytes
        bool is_end_of_word;

    Trie()
        : is_end_of_word{false}
        , children{nullptr}
    {}

    bool startsWith(std::string prefix);
    void insert(std::string word); //declaration
    bool search(std::string word);
};

void Trie::insert(std::string word) { //definition
    Trie* curr = this;

    for (unsigned char c: word) {
        int index = c - 'a'; // index still similar to word -- smart

        // i.e path does not exist.. create a new one
        if (curr->children[index] == nullptr) {
            curr->children[index] = new Trie();
        }
        
        curr = curr->children[index]; // shif curr to the next index node
    }

    // curr pointer to end_of_word
    curr->is_end_of_word = true;
    
};

bool Trie::search(std::string word) {
    Trie* curr = this;

    for (char c: word){
        int index = c - 'a';

        if (curr->children[index] == nullptr)
            return false;

        // if (curr->children[index] != nullptr && curr->is_end_of_word ==true)
        //     return true;

        curr = curr->children[index];
    }
    // return false;
    return curr->is_end_of_word;
}

bool Trie::startsWith(std::string prefix) {
    Trie* curr = this;
    for (char c: prefix) {
        int index = c - 'a';

        if (curr->children[index] == nullptr)
            return false;

        curr = curr->children[index];
    }

    return true;
}

int main() {

    Trie* trie = new Trie();
    std::cout << trie->search("apple") << std::endl;
    trie->insert("apple");
    std::cout << trie->startsWith("app") << std::endl;
    std::cout << trie->search("app") << std::endl;
    std::cout << trie->search("sam") << std::endl;

    delete trie;
}
