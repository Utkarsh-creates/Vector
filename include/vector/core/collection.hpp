#pragma once

#include <cstddef>
#include <vector>
#include "vector/core/vector_record.hpp"
namespace vdb {
class  collection{
    private:
        std::size_t dimension; //size_t is an unsigned integer data type in C and C++ used to represent the size of objects in bytes and to index arrays
        std::vector<VectorRecord> records;

    public:
    explicit collection(std::size_t dimension);     

    
    void add(const VectorRecord& record){ //VectorRecord& passing object by reference
        records.push_back(record);
    }

    const VectorRecord* get(std::uint64_t id) const{ //It means the function returns a pointer to a VectorRecord.
        for(std::size_t i=0;i<records.size();i++){
            if(records[i].id==id) return &records[i];
        }
        return nullptr;
    }
};


}