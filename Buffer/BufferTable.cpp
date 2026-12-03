#include <iostream>

#include <forward_list>

#include <vector>
#include "Hash.h"
using namespace std;

struct BufferTag
{
  int one;
  int two;
  int three;
  int four;
};
struct  Page
{
    string x;
};


struct DataEntry
{
  BufferTag bufferTag;
  int BufferId;
};
class BufferTable
{
private:
  int BufferTableSize;
  vector<std::forward_list<DataEntry>> *BuffferTable;

public:
  BufferTable(int BufferTableSize)
  {
    this->BufferTableSize = BufferTableSize;
    this->BuffferTable = new std::forward_list<DataEntry>[BufferTableSize];
  }
  void InsertToBufferTable(DataEntry Element)
  {
    int index=this->HashTag(Element.bufferTag);
    // ✅ Modifies the actual list inside the table
    this->
    BuffferTable[index].insert(Element);
  }
  int HashTag(BufferTag bufferTag){
     uint32_t h = hyena::HashTagFields(bufferTag.one, bufferTag.two, bufferTag.three, bufferTag.four);
     return static_cast<int>(hyena::BucketFor(h, this->BufferTableSize));
  }
  int GetPageIdInBufferPool(BufferTag tag){
    int index =this->HashTag(tag);
    int PageIndex=this->BuffferTable->get_allocator(index);
    return PageIndex;
  }
  std::forward_list<DataEntry> *ReturnBufferTableElemnts()
  {
    return this->BuffferTable;
  }
  bool isPageInBufferPool(DataEntry buffer)
  {
  }
  ~BufferTable()
  {
    delete[] this->BuffferTable;
  }
};


// buffer table mocking
/*
buffer table contains a hash table. this hash table is just an array of linked list
each linked list element is an object that has buffer tag and buffer id

*/