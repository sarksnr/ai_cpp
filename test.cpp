
//This file is made by AI to test the headerfiles I made gng 💔

#include <iostream>
#include <string>
#include <vector>
#include "vector_store.hpp"
#include "embedder.hpp"

int main() {
    std::vector<std::string> docs = {
        "C++20 std::span provides a lightweight non-owning view over contiguous sequences.",
        "Raga Mohanam uses the pentatonic scale Sa Ri Ga Pa Dha on the bansuri.",
        "Black-Scholes prices European options under constant volatility.",
        "Binary fstream with std::ios::binary avoids newline translation bugs when saving raw floats."
    };

    auto first = get_embedding(docs[0]);
    VectorStore store(first.size());
    store.add(docs[0], first);

    for (std::size_t i = 1; i < docs.size(); ++i) {
        store.add(docs[i], get_embedding(docs[i]));
    }

    store.save("real_index.bin");

    std::string question = "How do I avoid bugs when saving raw floats to disk in C++?";
    auto results = store.search(get_embedding(question), 2);

    std::string context;
    std::cout << "Retrieved:\n";
    for (const auto& r : results) {
        std::cout << "  [" << r.index << "] score=" << r.score << " | " << r.chunk << '\n';
        context += "- " + r.chunk + "\n";
    }

    std::string prompt =
        "Answer the question using only the context below.\n\n"
        "Context:\n" + context + "\n"
        "Question: " + question + "\n"
        "Answer:";

    std::cout << "\nAnswer:\n" << generate(prompt) << '\n';
    return 0;
}
