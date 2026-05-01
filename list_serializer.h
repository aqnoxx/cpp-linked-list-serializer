#ifndef LIST_SERIALIZER_H
#define LIST_SERIALIZER_H

#include <string>
#include <fstream>
#include <vector>
#include <cstdint>
#include <algorithm>


struct ListNode {
    ListNode* prev = nullptr;
    ListNode* next = nullptr;
    ListNode* rand = nullptr;
    std::string data;
};

class ListSerializer
{
public:
    static ListNode* deserializeFromFile(const std::string& filename); //чтение из файла
    static bool serializeToFile(ListNode* head, const std::string& filename); //запись в файл

    static void destroyListNode(ListNode* head);
private:
    //Бинарный IO
    static void writeUint64(std::ostream& os, uint64_t value);
    static void writeInt64(std::ostream& os, int64_t value);
    static void writeString(std::ostream& os, const std::string& str);
};

#endif // LIST_SERIALIZER_H
