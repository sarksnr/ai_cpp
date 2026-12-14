#pragma once

#include<span>
#include<cmath>
#include<cstddef>
#include<stdexcept>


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

void normalize(std::span<const float> v){
	float norm  = l2_norm(v);
	if(norm > 0.0f){
		for(float &x : v){
			x /= norm;
		}
	}
}
