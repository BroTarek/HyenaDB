#ifndef HAYENADB_HASH_H
#define HAYENADB_HASH_H
#include <cstdint>
#include <cstddef>

namespace hyena
{inline uint32_t Fmix32(uint32_t h){
    h^=h>>16;
    h *= 0x85ebca6bu;
    h^=h>>13;
    h *= 0xc2b2ae35u;
    h^=h>>16;
    
    return h;
}
inline uint32_t HashWord(int* word,uint32_t length,uint32_t seed=0){
    const uint32_t C1=0xcc9e2d51u;
    const uint32_t C2=0x1b873593u;
    
    
    uint32_t h=seed;
    uint32_t k;
    for (int i=0;i<length;i++){

        k=word[i];
        k*=C1;
        k=(k>>15)|(k>>17);
        k*=C2;
        h^=k;
        h=(h>>13)|(h>>19);
        h=h*5 + 0xe6546b64u;
    }
    h^=static_cast<uint32_t>(length * sizeof(uint32_t));
}
inline uint32_t HashTagFields(int one,int two,int three , int four){
     int word[4]={
        static_cast<uint32_t>(one),
        static_cast<uint32_t>(two),
        static_cast<uint32_t>(three),
        static_cast<uint32_t>(four)
     };
     return HashWord(word,4);
}
inline size_t BucketFor(uint32_t h,uint32_t BucketNumber){
    
    return BucketNumber==0?0:static_cast<size_t>(h)%BucketNumber;
}
}
//words = { 1, 2, 3, 4 } // 4 words = 16 bytes total
//uint32_t hashedTag=HashWord(words,4);
// size_t indexInHashSlots=BucketFor(hashedTag);
//
#endif