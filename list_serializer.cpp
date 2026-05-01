#include "list_serializer.h"

ListNode* ListSerializer::deserializeFromFile(const std::string& filename) {
    std::ifstream in(filename);

    if(!in.is_open()) {
        throw std::runtime_error("Can't open file: " + filename);
    }

    std::vector<ListNode*> nodes;
    nodes.reserve(1'000'000);
    std::vector<int32_t> randIndices;
    randIndices.reserve(1'000'000);
    std::string line;


    while(getline(in, line)) {
        size_t pos = line.rfind(";");

        if(pos == std::string::npos) {
            continue;
        }

        std::string data = line.substr(0, pos);
        int32_t randIndex = stoll(line.substr(pos+1));

        ListNode* node = new ListNode();
        node->data = data;
        nodes.push_back(node);
        randIndices.push_back(randIndex);
    }

    if(nodes.empty()) {
        return nullptr;
    }

    for(size_t i = 0; i < nodes.size(); ++i) {
        if(i > 0) nodes[i]->prev = nodes[i - 1];
        if(i + 1 < nodes.size()) nodes[i]->next = nodes[i + 1];
    }

    for(size_t i = 0; i < randIndices.size(); ++i) {
        int32_t index = randIndices[i];

        if(index > 0 && static_cast<size_t>(index) < nodes.size()) {
            nodes[i]->rand = nodes[index];
        }
    }

    return nodes[0];
}

bool ListSerializer::serializeToFile(ListNode* head, const std::string& filename) {
    std::ofstream out(filename, std::ios::binary);

    if(!out.is_open()) {
        throw std::runtime_error("Can't open file: " + filename);
    }

    if (!out.good()) {
        return false;
    }

    std::vector<ListNode*> nodes;
    for (ListNode* curr = head; curr != nullptr; curr = curr->next) {
        nodes.push_back(curr);
    }

    writeUint64(out, static_cast<uint64_t>(nodes.size()));

    std::vector<ListNode*> ordered = nodes;

    for (size_t i = 0; i < nodes.size(); ++i) {
        writeString(out, nodes[i]->data);

        int64_t randIndex = -1;
        if (nodes[i]->rand != nullptr) {
            auto it = std::find(ordered.begin(), ordered.end(), nodes[i]->rand);
            if (it != ordered.end()) {
                randIndex = static_cast<int64_t>(std::distance(ordered.begin(), it));
            }
        }
        writeInt64(out, randIndex);
    }

    return out.good();
}

void ListSerializer::destroyListNode(ListNode* head) {
    while(head != nullptr) {
        ListNode* tmp = head;
        head = head->next;
        delete tmp;
    }
}

//Бинарный IO
void ListSerializer::writeUint64(std::ostream& os, uint64_t value) {
    os.write(reinterpret_cast<const char*>(&value), sizeof(value));
    if (!os.good()) throw std::runtime_error("Failed to write uint64");
}

void ListSerializer::writeInt64(std::ostream& os, int64_t value) {
    os.write(reinterpret_cast<const char*>(&value), sizeof(value));
    if (!os.good()) throw std::runtime_error("Failed to write int64");
}

void ListSerializer::writeString(std::ostream& os, const std::string& str) {
    writeUint64(os, static_cast<uint64_t>(str.size()));
    if (!str.empty()) {
        os.write(str.data(), static_cast<std::streamsize>(str.size()));
        if (!os.good()) throw std::runtime_error("Failed to write string data");
    }
}

