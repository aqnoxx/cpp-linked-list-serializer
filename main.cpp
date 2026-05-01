#include <iostream>

#include "list_serializer.h"

int main()
{
    try {
        ListNode* list = ListSerializer::deserializeFromFile("inlet.in");

        if(!ListSerializer::serializeToFile(list, "outlet.out")) {
            std::cerr << "Failed to write outlet.out";
            ListSerializer::destroyListNode(list);
            return 1;
        }

        ListSerializer::destroyListNode(list);
        return 0;
    } catch (const std::exception& ex){
        std::cerr << "Error:" << ex.what() << '\n';
        return 2;
    }
}
