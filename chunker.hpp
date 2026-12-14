#pragma once

#include<stdexcept>
#include<iostream>
#include<string_view>
#include<string>
#include<vector>

inline std::vector<std::string> chunker(std::string_view s,std::size_t chunk_size, std::size_t overlap){
	if (chunk_size == 0 || overlap >= chunk_size) throw std::invalid_argument("Invalid chunk_size or overlap");
	std::vector<std::string> v;
	for(std::size_t i=0; i<s.length();i+=chunk_size-overlap){
			v.emplace_back(s.substr(i, chunk_size));
			if (i + chunk_size >= s.length()) break;
	}
	return  v;
}

inline void chunkr_parsed(){

	std::string s;
	std::size_t chunk_size;
	std::size_t overlap;
	std::getline(std::cin, s);
	std::cin>>chunk_size>>overlap;

	std::vector<std::string> v = chunker(s, chunk_size, overlap);

	for(std::size_t i=0; i<v.size(); i++){
		std::cout<<v.at(i)<<"\n";
	}

}
