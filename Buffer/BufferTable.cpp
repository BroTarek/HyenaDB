#include <forward_list>
#include <vector>
#include "Hash.h"

struct BufferTag
{
    int one;
    int two;
    int three;
    int four;

    bool operator==(const BufferTag& other) const
    {
        return one == other.one && two == other.two &&
               three == other.three && four == other.four;
    }
};

struct DataEntry
{
    BufferTag bufferTag;
    int BufferId;
};

class BufferTable
{
private:
    std::vector<std::forward_list<DataEntry>> HashSlotArray;

public:
    explicit BufferTable(size_t size) : HashSlotArray(size) {}

    void InsertToHashSlotArray(const DataEntry& Element)
    {
        if (HashSlotArray.empty()) return;

        uint32_t hashedTag = hyena::HashTagFields(
            Element.bufferTag.one,
            Element.bufferTag.two,
            Element.bufferTag.three,
            Element.bufferTag.four
        );
        size_t indexInHashSlots = hyena::BucketFor(hashedTag, HashSlotArray.size());

        // Reference (&) so we modify the actual list inside HashSlotArray
        auto& bucket = HashSlotArray[indexInHashSlots];

        // Traverse to update if the tag already exists
        for (auto& entry : bucket)
        {
            if (entry.bufferTag == Element.bufferTag)
            {
                entry.BufferId = Element.BufferId;
                return;
            }
        }

        // Not found: insert at the front in O(1)
        bucket.push_front(Element);
    }
};