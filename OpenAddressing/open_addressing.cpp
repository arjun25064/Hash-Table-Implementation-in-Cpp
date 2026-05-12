#include <iostream>
#include <list>
#include <vector>
#include <optional>

template <typename K, typename V> // <key,value> generic type
class OpenAddressingHashMap
{
private:
    // entry represents one slot in hashmap
    struct Entry
    {
        K key;              // key
        V value;            // value
        bool isOccupied;    // true, if slot is occupied
        bool isDeleted;     // true, if entry was deleted (dead slot)
        Entry() : isOccupied(false), isDeleted(false) {}
    };

    std::vector<Entry> table; // hash table
    int capacity;             // total size of hash table
    int size;                 // represents the number of entries in table

    // hash()
    // takes a key and returns index in hash table
    int hash(const K &key) const
    {
        return std::hash<K>{}(key) % capacity;
    }

public:
    // constructor
    // initializes capacity to 8 initially
    OpenAddressingHashMap(int cap = 8) : capacity(cap), size(0)
    {
        table.resize(capacity); // init hash table 
    }

    // insert key,value pair into hash table
    void insert(const K &key, const V &value)
    {

        // if table is hald full then resize
        if (size >= capacity / 2)
            resize();

        int idx = hash(key); // get index to place key

        // linear probing as long as slot is occupied and its not deleed and dosen't already hold key
        while (
            table[idx].isOccupied && //  slot is occupied
            !table[idx].isDeleted && //  slot is deleted
            table[idx].key != key    //  slot is not same as key
        )
        {
            idx = (idx + 1) % capacity;
        }

        if (!table[idx].isOccupied || table[idx].isDeleted)
        {
            // slot is empty or slot is dead
            table[idx].key = key;
            table[idx].value = value;
            table[idx].isOccupied = true;
            table[idx].isDeleted = false;
            ++size;
        }
        else
        {
            table[idx].value = value; // key already exists
        }
    }

    // get()
    // get value if key is inserted
    std::optional<V> get(const K &key) const
    {
        int idx = hash(key);
        while (table[idx].isOccupied)
        {
            if (!table[idx].isDeleted && table[idx].key == key)
            {
                return table[idx].value;
            }
            idx = (idx + 1) % capacity;
        }
        return std::nullopt;
    }

    // remove()
    // remove key from table
    void remove(const K &key)
    {
        int idx = hash(key);
        while (table[idx].isOccupied)
        {
            if (!table[idx].isDeleted && table[idx].key == key)
            {
                table[idx].isDeleted = true;
                --size;
                return;
            }
            idx = (idx + 1) % capacity;
        }
    }
    
private:
    // resize()
    // resizing hash table
    void resize()
    {
        int newCapacity = capacity * 2;
        std::vector<Entry> newTable(newCapacity);

        // rehashing every value in table
        for (const auto &entry : table)
        {
            if (entry.isOccupied && !entry.isDeleted)
            {
                int idx = std::hash<K>{}(entry.key) % newCapacity;
                while (newTable[idx].isOccupied)
                {
                    idx = (idx + 1) % newCapacity;
                }
                newTable[idx] = entry;
            }
        }

        table = std::move(newTable); // avoid copying vector
        capacity = newCapacity;
    }
};


// example
int main() {
    OpenAddressingHashMap<int,std::string> map;
    map.insert(1 , "One");
    map.insert(2 , "Two");

    auto res = map.get(2);
    if (res.has_value()) {
        std :: cout << "key = 2 , value = " << res.value() << std :: endl;  
    }
    return 0;
}