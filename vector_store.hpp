#pragma once

#include<span>
#include<cmath>
#include<cstddef>
#include<stdexcept>
#include<algorithm>
#include<vector>
#include<utility>
#include<string>

float l2_norm(std::span<const float> v){
	float l=0;
	for(float i : v){
		l+= i*i;
	}
	return std::sqrt(l);
}

float dot_product(std::span<const float> a, std::span<const float> b){
	float dp = 0.0f;
	if(a.size()!=b.size()){
		throw std::invalid_argument("dot_product: dimension mismatch");
	}else{
		for(std::size_t i=0; i < a.size(); i++){
			dp+=a[i]*b[i];
		}
	}
	return dp;
}

void normalize(std::span<float> v){
	float norm  = l2_norm(v);
	if(norm > 0.0f){
		for(float &x : v){
			x /= norm;
		}
	}
}

float cosine_similiarity(std::span<const float> a, std::span<const float> b){
	float denom = l2_norm(a)*l2_norm(b);
	if(denom==0.0f){
		return 0.0f;
	}
	return dot_product(a,b)/denom;
}

struct SearchResult {
    std::string chunk;
    float score;
    std::size_t index;

};


class  VectorStore{
	private:
		std::size_t dim_;
		std::vector<float> embeddings_;
		std::vector<std::string> chunks_;
	public:
		explicit VectorStore(std::size_t dim): dim_(dim){
			if(dim == 0){
				throw std::invalid_argument("Dimensions are 0");
			}
		}
		void add(std::string chunk, std::span<const float> embedding){
			if(embedding.size() != dim_){
				throw std::invalid_argument("Embedding size mismatch with dimension size");
			}
			std::size_t offset = embeddings_.size();
			embeddings_.insert(embeddings_.end(),embedding.begin(),embedding.end());
			normalize(std::span<float>(embeddings_.data()+offset,dim_));
			chunks_.push_back(std::move(chunk));
		}

		std::vector<SearchResult> search(std::span<const float> query, std::size_t top_k) const {
			if(query.size() != dim_){
				throw std::invalid_argument("query size does not match dim size");
			}
			if(chunks_.empty() || top_k==0){
				return {};
			}
			else
			{
				std::vector<float> q(query.begin(), query.end());
				normalize(q);
				std::vector<std::pair<float, std::size_t>> scored;
				scored.reserve(chunks_.size());
				for(std::size_t i = 0; i < chunks_.size(); i++){
					std::span<const float> row(embeddings_.data() + i * dim_, dim_);
					scored.push_back({dot_product(q, row), i});
				}
				std::size_t k = std::min(top_k, scored.size());
				std::partial_sort(
    					scored.begin(),
    					scored.begin() + k,
    					scored.end(),
    					[](const auto& a, const auto& b) { return a.first > b.first; }
				);

				std::vector<SearchResult> results;
				results.reserve(k);
				for (std::size_t i = 0; i < k; ++i) {
				    std::size_t idx = scored[i].second;
				    results.push_back({chunks_[idx], scored[i].first, idx});
				}
				return results;
			}
		}
};

