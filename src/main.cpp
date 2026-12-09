#include <iostream>
#include "vector/core/vector_record.hpp"
#include "vector/core/collection.hpp"

int main(){
    vdb::VectorRecord first; //sturct object
    first.id=101;
    first.values={1.2f,3.2f,3.5f};
    vdb::collection emb(700);
    emb.add(first);
    const vdb::VectorRecord* result= emb.get(900);
    if(result !=nullptr){
        std::cout<<"ID "<<result->id<<'\n';  //result -> id is same as (*result).id same for vectors as well
        for(float value : result->values){
            std::cout<<value<<"\n";
        }
    }
    else{
        std::cout<<"Record not found";
    }

    return 0;
}


// VectorRecord record	An actual object
// VectorRecord& record	Reference to an object
// VectorRecord* record	Pointer to an object
// const VectorRecord&	Read-only reference
// const VectorRecord*	Pointer to a read-only object