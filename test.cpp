//This file is made by AI to test the headerfiles I made gng 💔

#include <iostream>
#include <vector>
#include "vector_store.hpp"

int main() {
	VectorStore store(3);
	store.save("index.bin");
	VectorStore loaded = VectorStore::load("index.bin");
    // Unnormalized dummy embeddings (direction matters, not magnitude)
	store.add("chunk about C++ systems",  std::vector<float>{10.0f, 0.0f, 0.0f});
	store.add("chunk about stoic math",   std::vector<float>{0.0f, 5.0f, 0.0f});
	store.add("chunk about quant C++",    std::vector<float>{8.0f, 6.0f, 0.0f});
	store.add("chunk about engineering", std::vector<float>{0.0f, 0.0f, 3.0f});
    // Query mostly aligned with the first and third chunks
    	std::vector<float> query = {1.0f, 0.5f, 0.0f};
    	auto results = store.search(query, 3);

    	std::cout << "Top " << results.size() << " results:\n";
    	for (const auto& r : results) {
       		std::cout << "  [" << r.index << "] score=" << r.score
                  << " | " << r.chunk << '\n';
    	}

   	return 0;
}
