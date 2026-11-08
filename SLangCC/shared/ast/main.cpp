#include <iostream>
#include "node.h"

int main(int argc, char **argv) {
    Node* child1 = new Node("Hello", 1.2,0);
    Node* myNode = new Node(std::string("Parent"),std::string("Dirty Durcan"),child1 ,1);
    myNode->printNode();
    std::cout << "ending. No issue" << std::endl;
}