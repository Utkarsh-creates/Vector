#include <cstdint>
#include <iostream>
#include <optional>
#include <vector>

#include "vector/core/vector_record.hpp"
#include "vector/core/collection.hpp"

int main()
{
    vdb::VectorRecord vols1;
    vols1.id = 101;
    vols1.values = {5, 2, 4, 6, 7};

    vdb::VectorRecord vols2;
    vols2.id = 102;
    vols2.values = {3, 8, 1, 5, 9};

    vdb::VectorRecord vols3;
    vols3.id = 103;
    vols3.values = {6, 4, 7, 2, 8};

    vdb::VectorRecord vols4;
    vols4.id = 104;
    vols4.values = {1, 5, 9, 3, 6};

    vdb::VectorRecord vols5;
    vols5.id = 105;
    vols5.values = {7, 2, 5, 8, 4};

    vdb::VectorRecord vols6;
    vols6.id = 205;
    vols6.values = {2, 5, 8, 4};

    std::vector<vdb::VectorRecord> set = {vols1, vols2, vols3, vols4, vols5, vols6};

    vdb::collection test(5);
    // Testing add
    for (std::size_t i = 0; i < set.size(); i++)
    {
        if (test.add(set[i]))
        {
            std::cout << "Added Value " << set[i].id << "\n";
        }
        else
        {
            std::cout << "Recheck Values\n";
        }
    }
    if(test.add(set[1])){
        std::cout << "Added Value " << set[1].id << "\n";
    }
    else{
        std::cout << "alreay Exist\n";
    }


    // Testing Nearest Neighbour euclidian distance
    std::vector<float> test_vector(5, 1);
    std::optional<vdb::SearchResult> search = test.search(test_vector);
    std::uint64_t value = 0;
    if (search != std::nullopt)
    {
        value = search->id;
        std::cout << "The Closest Vector is: " << search->id;
        std::cout << "\nThe Distance " << search->distance;

        // Testing Search IDs
        const vdb::VectorRecord *result = test.get(value);
        if (result != nullptr)
        {
            std::cout << "\nID " << result->id << '\n'; // result -> id is same as (*result).id same for vectors as well
            for (float value : result->values)
            {
                std::cout << value << "\n";
            }
        }
        else
        {
            std::cout << "Record not found";
        }
        bool rem = test.remove(value);
        if (rem)
        {
            std::cout << "Removed Nearest Vector Sucessfully";
        }
        else
        {
            std::cout << "Vector Not found";
        }
    }
    else
    {
        std::cout << "Check Exception";
    }


//removing all the v
    for(std::size_t j=0;j<set.size();j++){
        bool rem = test.remove(set[j].id);
        if (rem)
        {
            std::cout << "\nRemoved Vector Sucessfully\n";
        }
        else
        {
            std::cout << "\nVector Not found";
        }
    }


    // Testing Nearest Neighbour euclidian distance
    std::vector<float> testvector(5, 1);
    std::optional<vdb::SearchResult> sear = test.search(testvector);
    std::uint64_t va = 0;
    if (sear != std::nullopt)
    {
        va = search->id;
        std::cout << "The Closest Vector is: " << search->id;
        std::cout << "The Distance " << search->distance;
    }
    else
    {
        std::cout << "Check Exception";
    }
    



    return 0;
}

// VectorRecord record	An actual object
// VectorRecord& record	Reference to an object
// VectorRecord* record	Pointer to an object
// const VectorRecord&	Read-only reference
// const VectorRecord*	Pointer to a read-only object