#include "list.hpp"
#include <ostream>

namespace list {

Node* from_string(const char* s) {
    Node* head = nullptr;
    Node* tail = nullptr;

    while (*s != '\0'){
        Node* new_node = new Node{*s, nullptr};
        
        if (head == nullptr){
            head = new_node;
        }
        else{
            tail->next = new_node;
        }
        tail = new_node;
        ++s;
    }

    return head;
}

void free(Node* head) {
    while (head != nullptr) {
        Node* next_node = head->next;
        delete head;
        head = next_node;
    }
}

void print(std::ostream& out, Node* head){
    while (head != nullptr){
        out << head->data;
        head = head->next;
    }
}

}

