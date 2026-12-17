#pragma once
#include <cstdint>
#include <vector>
#include <unordered_map>
#include <iostream>
namespace vdb{

    class hnsw{
        private:
        std::unordered_map<std::uint64_t, std::vector<uint64_t>> graph;
        public:

        void addNode(std::uint64_t id){
            graph.emplace(id, std::vector<std::uint64_t>{});
        }
    };
}