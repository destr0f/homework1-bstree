#ifndef HOMEWORK1_BSTREE_HEADER_HPP
#define HOMEWORK1_BSTREE_HEADER_HPP

#include <iostream>
#include <string>
#include <fstream>
using namespace std;

namespace tree
{
    class BSTree
    {
        private:
            struct Node
            {
                int value;
                Node* left;
                Node* right;
                Node(int value) : value(value), left(nullptr), right(nullptr) {}
            };

            Node* root;

            // приватные рекурсивные помощники
            Node* insertNode(Node* node, int value);
            Node* removeNode(Node* node, int value);
            Node* findMin(Node* node) const; //
            bool findNode(Node* node, int value) const;
            void destroyTree(Node* node);
            Node* copyTree(Node* node);

            // обходы рекурсивные
            void preOrder (Node* node, ostream& os) const;
            void inOrder (Node* node, ostream& os) const;
            void postOrder (Node* node, ostream& os) const;

            // для сохранения в файл (используем pre-order чтобы восстановить структуру)
            void saveNode(Node* node, ostream& os) const;

        public:
            // конструкторы деструкторы
            BSTree();
            BSTree(const BSTree& other); // копирование
            BSTree(BSTree&& other) noexcept; // перемещение
            ~BSTree();

            BSTree& operator=(const BSTree& other);
            BSTree& operator=(BSTree&& other) noexcept;

            // операции с деревом
            void insert(int value); // добавить узел
            void remove(int value); // удалить узел
            bool find(int value) const; // найти
            void clear(); // удалить всё дерево

            // обходы - пишут в переданный поток
            void printPreOrder(ostream& os) const;
            void printInOrder(ostream& os) const;
            void printPostOrder(ostream& os) const;

            // файлы
            void saveToFile(const string& filename) const;
            void loadFromFile(const string& filename);

            // оператор вывода (по умолчанию in-order - отсортированный вид)
            friend ostream& operator<<(ostream& os, const BSTree& tree);
    };
}

#endif //HOMEWORK1_BSTREE_HEADER_HPP