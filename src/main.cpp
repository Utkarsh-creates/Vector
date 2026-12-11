#include <iostream>
#include "vector/core/vector_record.hpp"
#include "vector/core/collection.hpp"

int main(){
    vdb::VectorRecord first; //sturct object
    first.id=101;
    first.values={1.2f,3.2f,3.5f};
    vdb::collection emb(3);
    // const vdb::VectorRecord* result= emb.get(101);
    // if(result !=nullptr){
    //     std::cout<<"ID "<<result->id<<'\n';  //result -> id is same as (*result).id same for vectors as well
    //     for(float value : result->values){
    //         std::cout<<value<<"\n";
    //     }
    // }
    // else{
    //     std::cout<<"Record not found";
    // }
    // bool flag=emb.remove(101);
    // if(flag==true){
    //     std::cout<<"Deleted the Value \n";
    // }
    // else{
    //     std::cout<<"Invalid Index";
    // }
    // bool flag=emb.add(first);
    // if(flag==true){
    //     std::cout<<"Dimensions matched. Accepted  the value\n";
    // }

    // else{
    //     std::cout<<"Dimension Mismatch";
    // }

    // vdb::VectorRecord sec; //sturct object
    // sec.id=102;
    // sec.values={1.2f,3.2f,3.5f};

    // bool fl=emb.add(sec);
    // if(fl==true){
    //     std::cout<<"Accepted  the value\n";
    // }

    // else{
    //     std::cout<<"Rejected";
    // }
    
    return 0;
}


// VectorRecord record	An actual object
// VectorRecord& record	Reference to an object
// VectorRecord* record	Pointer to an object
// const VectorRecord&	Read-only reference
// const VectorRecord*	Pointer to a read-only object