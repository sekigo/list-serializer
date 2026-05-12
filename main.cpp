#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <unordered_map>
#include <stdexcept>
#include <cstdint>

struct ListNode {
    ListNode* prev = nullptr;
    ListNode* next = nullptr;
    ListNode* rand = nullptr;
    std::string data;
};

// inlet.in -> linked list
// Format per line: <data>;<rand_index>
// rand_index is -1 for nullptr; rfind handles data containing ';'
ListNode* buildFromTextFile(const std::string& path) {
    std::ifstream in(path);
    if (!in.is_open())
        throw std::runtime_error("Cannot open: " + path);

    std::vector<std::string> dataVec;
    std::vector<int32_t>     randVec;

    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        auto sep = line.rfind(';');
        if (sep == std::string::npos)
            throw std::runtime_error("Malformed line: " + line);
        dataVec.push_back(line.substr(0, sep));
        randVec.push_back(std::stoi(line.substr(sep + 1)));
    }

    auto n = static_cast<uint32_t>(dataVec.size());
    if (n == 0) return nullptr;

    std::vector<ListNode*> nodes(n);
    for (uint32_t i = 0; i < n; ++i) {
        nodes[i] = new ListNode();
        nodes[i]->data = std::move(dataVec[i]);
    }
    for (uint32_t i = 0; i < n; ++i) {
        nodes[i]->prev = (i > 0)       ? nodes[i - 1] : nullptr;
        nodes[i]->next = (i + 1 < n)   ? nodes[i + 1] : nullptr;
        int32_t ri = randVec[i];
        nodes[i]->rand = (ri >= 0 && static_cast<uint32_t>(ri) < n)
                             ? nodes[ri] : nullptr;
    }
    return nodes[0];
}

// Binary format:
//   [uint32 N]
//   for each node: [uint32 data_len][data_len bytes][int32 rand_idx]
// Node order matches list order (head first); prev/next are implicit.
void serialize(ListNode* head, const std::string& path) {
    std::vector<ListNode*>            nodes;
    std::unordered_map<ListNode*, int32_t> idx;

    for (ListNode* cur = head; cur; cur = cur->next) {
        idx[cur] = static_cast<int32_t>(nodes.size());
        nodes.push_back(cur);
    }

    std::ofstream out(path, std::ios::binary);
    if (!out.is_open())
        throw std::runtime_error("Cannot open: " + path);

    auto n = static_cast<uint32_t>(nodes.size());
    out.write(reinterpret_cast<const char*>(&n), sizeof(n));

    for (auto* node : nodes) {
        auto len = static_cast<uint32_t>(node->data.size());
        out.write(reinterpret_cast<const char*>(&len), sizeof(len));
        out.write(node->data.data(), len);
        int32_t ri = node->rand ? idx.at(node->rand) : -1;
        out.write(reinterpret_cast<const char*>(&ri), sizeof(ri));
    }
}

ListNode* deserialize(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in.is_open())
        throw std::runtime_error("Cannot open: " + path);

    uint32_t n;
    in.read(reinterpret_cast<char*>(&n), sizeof(n));
    if (n == 0) return nullptr;

    std::vector<ListNode*> nodes(n);
    std::vector<int32_t>   randIdxVec(n);

    for (uint32_t i = 0; i < n; ++i) {
        nodes[i] = new ListNode();
        uint32_t len;
        in.read(reinterpret_cast<char*>(&len), sizeof(len));
        nodes[i]->data.resize(len);
        in.read(nodes[i]->data.data(), len);
        in.read(reinterpret_cast<char*>(&randIdxVec[i]), sizeof(int32_t));
    }
    for (uint32_t i = 0; i < n; ++i) {
        nodes[i]->prev = (i > 0)       ? nodes[i - 1] : nullptr;
        nodes[i]->next = (i + 1 < n)   ? nodes[i + 1] : nullptr;
        int32_t ri = randIdxVec[i];
        nodes[i]->rand = (ri >= 0 && static_cast<uint32_t>(ri) < n)
                             ? nodes[ri] : nullptr;
    }
    return nodes[0];
}

void freeList(ListNode* head) {
    while (head) {
        ListNode* next = head->next;
        delete head;
        head = next;
    }
}

int main() {
    try {
        ListNode* head = buildFromTextFile("inlet.in");
        serialize(head, "outlet.out");
        freeList(head);
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
