
#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <utility>

struct pair_hash { 
    inline size_t operator()(const std::pair<int, int>& v) const { 
        return std::hash<int>{}(v.first) ^ (std::hash<int>{}(v.second) << 1);
    }
};

using TPairs = std::pair<int, int>;
using PairsMap = std::unordered_map<int, TPairs>;
// using PairsMap = std::unordered_map<TPairs, int, pair_hash>;

struct MBPE {
    std::vector<int> encoded_tokens;
    PairsMap mapper;
};

std::vector<int> merge(const std::vector<int>& tokens, const std::pair<int, int>& pair_byte, const int id);


// original implementation of Byte-Pair Encoding algorithim
std::vector<std::string> original_BPE(const std::string& text, const int contiguous_lenght, const int iteration = 3) {

    std::vector<std::string> split_text;
    std::string temp_pair;

    int counter = 0;
    for (decltype(text.size()) index = 0; index != text.length(); ++index) {
        // std::cout << text[index] << std::endl;
        temp_pair += text[index];

        if (++counter == contiguous_lenght) {
            split_text.push_back(temp_pair);
            temp_pair.clear();
            counter = 0;
        }
    }

    if (!temp_pair.empty())
        split_text.push_back(temp_pair);

    return split_text;
}


// modified implementation of BPE for LLMs
MBPE modified_BPE(std::vector<int> tokens, int num_merges) {
    PairsMap pair_byte_mapper;
    
    for (int z = 0; z < num_merges; ++z) {
        std::unordered_map<std::pair<int, int>, int, pair_hash> counts;
        for (size_t i = 0; i + 1 < tokens.size(); ++i) {
            counts[{tokens[i], tokens[i+1]}]++;
        }

        if (counts.empty()) break;
        auto best_pair = std::max_element(counts.begin(), counts.end(), 
            [](const auto& a, const auto& b) {
                if (a.second != b.second) return a.second < b.second;
                return a.first < b.first; 
            });

        if (best_pair->second < 2) break; // stop if no pairs repeat

        int new_id = 256 + z;
        tokens = merge(tokens, best_pair->first, new_id);
        pair_byte_mapper[new_id] = best_pair->first;
    }
    
    return {tokens, pair_byte_mapper};
}

template<size_t N>
void decode_BPE(int (&encoded_byte)[N], const MBPE& result) {

    std::vector<int> decoded_byte {};
    int size = sizeof(encoded_byte) / sizeof(encoded_byte[0]);

    for (int z = 0; z < size; ++z) {
        if (encoded_byte[z] > 255) { 
            PairsMap::const_iterator pairs = result.mapper.find(encoded_byte[z]); 

            if (pairs != result.mapper.end()) {
                decoded_byte.push_back(pairs->second.first);
                decoded_byte.push_back(pairs->second.second);
            }
        } else {
            decoded_byte.push_back(encoded_byte[z]);
        }
    }

    std::cout << '\n';
    std::cout << '\n';
    std::cout << "Size of decoded token" << decoded_byte.size() << std::endl;
    for (const int t: decoded_byte) {
        std::cout << static_cast<char>(t);// << ", ";
    }

}

int main() {

    // ===================== // ===================== // =================
    // BPE Modified
    std::cout << "Modified BPE Algorithm" << '\n';
    // std::string unicode = "Ｕｎｉｃｏｄｅ! 🅤🅝🅘🅒🅞🅓🅔‽ 🇺‌🇳‌🇮‌🇨‌🇴‌🇩‌🇪! 😄 The very name strikes fear and awe into the hearts of programmers worldwide. We all know we ought to support Unicode in our software (whatever that means—like using wchar_t for all the strings, right?). But Unicode can be abstruse, and diving into the thousand-page Unicode Standard plus its dozens of supplementary annexes, reports, and notes can be more than a little intimidating. I don’t blame programmers for still finding the whole thing mysterious, even 30 years after Unicode’s inception. \
    // A few months ago, I got interested in Unicode and decided to spend some time learning more about it in detail. In this article, I’ll give an introduction to it from a programmer’s point of view.";
   
    std::string unicode = "Hello, Worlld!";
    
    int contiguous_byte_lenght {2};
    int step_size {1}; // for the sliding window n-gram algorithim
    int vocab_size {276}; // the desired final vocabulary size
    int num_merges = vocab_size - 256;

    // convert string to utf-8 bytes using vect
    std::vector<int> tokens;
    for (unsigned char c: unicode) {
        tokens.push_back(static_cast<int>(c));
    }

    MBPE result = modified_BPE(tokens, num_merges);
    
    std::cout << '\n' << "Size of new tokens is: " << result.encoded_tokens.size() << '\n';
    
    for (const int p: result.encoded_tokens)
    std::cout << p << ", ";
    
    std::cout << '\n';
    std::cout << '\n';
    std::cout << '\n' << "Size of old tokens is: " << tokens.size() << '\n';
    for (const int p: tokens)
        std::cout << p << ", ";

    

    // ================================================================
    // ========================= decoder ==============================

    // int encoded_byte[651] = {239, 188, 181, 239, 189, 142, 239, 189, 137, 239, 189, 131, 239, 189, 143, 239, 189, 132, 239, 189, 133, 33, 32, 259, 133, 164, 259, 133, 157, 259, 133, 152, 259, 133, 146, 259, 133, 158, 259, 133, 147, 259, 133, 148, 264, 189, 32, 259, 135, 186, 264, 140, 259, 135, 179, 264, 140, 259, 135, 174, 264, 140, 259, 135, 168, 264, 140, 259, 135, 180, 264, 140, 259, 135, 169, 264, 140, 259, 135, 170, 33, 32, 259, 152, 132, 32, 84, 104, 256, 118, 273, 121, 32, 110, 97, 109, 256, 115, 116, 114, 105, 107, 101, 261, 102, 101, 268, 258, 274, 258, 119, 256, 257, 116, 111, 260, 104, 256, 104, 101, 268, 116, 261, 111, 102, 32, 112, 114, 111, 103, 114, 97, 109, 270, 114, 261, 119, 111, 114, 108, 100, 119, 105, 269, 46, 32, 87, 256, 97, 108, 108, 32, 107, 110, 111, 119, 32, 119, 256, 111, 117, 103, 104, 116, 260, 111, 271, 117, 112, 112, 111, 114, 265, \
    //     85, 110, 105, 99, 111, 100, 256, 257, 32, 111, 117, 114, 271, 111, 102, 116, 119, 268, 256, 40, 119, 104, 97, 116, 101, 118, 273, 260, 104, 97, 265, 270, 263, 115, 264, 148, 108, 105, 107, 256, 117, 115, 257, 103, 32, 119, 99, 104, 268, 95, 265, 102, 111, 114, 258, 108, 108, 260, 104, 256, 115, 116, 114, 257, 103, 115, 44, 32, 114, 105, 103, 104, 116, 63, 41, 46, 32, 66, 117, 265, 85, 110, 105, 99, 111, 100, 256, 99, 263, 32, 98, 256, 97, 98, 115, 116, 114, 117, 115, 101, 44, 258, 110, 272, 100, 105, 118, 257, 103, 32, 257, 116, 111, 260, 104, 256, 267, 111, 117, 115, 263, 100, 45, 112, 97, 103, 256, 85, 110, 105, 99, 111, 100, 256, 83, 116, 263, 100, 268, 272, 112, 108, 117, 261, 105, 116, 261, 100, 111, 122, 101, 110, 261, 111, 102, 271, 117, 112, 112, 108, 101, 270, 275, 268, 121, 258, 110, 110, 101, 120, 101, 115, 44, 32, 114, 101, 112, 111, 114, 116,\
    //      115, 44, 258, 110, 272, 110, 111, 116, 101, 261, 99, 263, 32, 98, 256, 109, 111, 114, 256, 267, 263, 258, 32, 108, 105, 116, 116, 108, 256, 257, 116, 105, 109, 105, 100, 97, 116, 257, 103, 46, 32, 73, 32, 100, 111, 110, 264, 153, 265, 98, 108, 97, 109, 256, 112, 114, 111, 103, 114, 97, 109, 270, 114, 261, 102, 111, 114, 271, 116, 105, 108, 108, 32, 102, 257, 100, 257, 103, 260, 104, 256, 119, 104, 111, 108, 256, 267, 257, 103, 32, 109, 121, 115, 116, 273, 105, 111, 117, 115, 44, 32, 101, 118, 101, 266, 51, 48, 32, 121, 101, 268, 115, 258, 102, 116, 273, 32, 85, 110, 105, 99, 111, 269, 264, 153, 261, 257, 99, 101, 112, 116, 105, 111, 110, 46, 32, 32, 32, 32, 32, 65, 32, 102, 101, 119, 32, 109, 111, 110, 267, 115, 258, 103, 111, 44, 32, 73, 32, 103, 111, 265, 257, 116, 273, 101, 115, 116, 101, 272, 257, 32, 85, 110, 105, 99, 111, 100, 256, 263, 272, 269, \
    //      99, 105, 269, 100, 260, 111, 271, 112, 101, 274, 271, 111, 109, 256, 116, 105, 109, 256, 108, 101, 268, 110, 257, 103, 32, 109, 111, 114, 256, 97, 98, 111, 117, 116, 262, 265, 257, 32, 269, 116, 97, 105, 108, 46, 32, 73, 110, 260, 104, 105, 115, 258, 114, 116, 105, 99, 108, 101, 44, 32, 73, 264, 153, 108, 108, 32, 103, 105, 118, 256, 263, 32, 257, 116, 114, 111, 100, 117, 99, 116, 105, 111, 110, 260, 111, 262, 265, 102, 114, 111, 109, 258, 32, 112, 114, 111, 103, 114, 97, 109, 270, 114, 264, 153, 261, 112, 111, 257, 265, 111, 102, 32, 118, 105, 101, 119, 46};
    
    
    int encoded_byte[12] = {72, 101, 256, 111, 44, 32, 87, 111, 114, 256, 100, 33};
    decode_BPE(encoded_byte, result);


    // ===================== // ===================== // =================
    // ========================== GPT2 Tokenizer =========================
    
}


// convert the byte pair into a single interger and merge to the bigger token
std::vector<int> merge(const std::vector<int>& tokens, const std::pair<int, int>& pair_byte, const int id) {
    
    std::vector<int> new_tokens;
    new_tokens.reserve(tokens.size()); // vector can never be laarger than the original

    size_t i = 0;
    while (i < tokens.size()) {
        
        // std::pair<int, int> token_byte = {tokens[i], tokens[i+1]};
        if (i + 1 < tokens.size() && pair_byte.first == tokens[i] && pair_byte.second == tokens[i+1]) {
            new_tokens.push_back(id);
            i += 2;

        } else {
            new_tokens.push_back(tokens[i]);
            i += 1;
        }
    }

    return new_tokens;

}
