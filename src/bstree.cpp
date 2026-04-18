#include "../include/header.hpp"
namespace tree
{
    // пустое дерево
    BSTree::BSTree() : root(nullptr) {}
    // копирование
    BSTree::BSTree(const BSTree& other) : root(nullptr) {root = copyTree(other.root);}
    // перемещение
    BSTree::BSTree(BSTree &&other) noexcept : root(other.root) {other.root = nullptr;}
    // деструктор - удаляем все узлы
    BSTree::~BSTree() {destroyTree(root);}
    // копирующее присваивание
    BSTree& BSTree::operator=(const BSTree &other)
    {
        if (&other == this) return *this;
        destroyTree(root); root = copyTree(other.root);
        return *this;
    }
    // перемещающее присваивание
    BSTree& BSTree::operator=(BSTree &&other) noexcept
    {
        if (&other == this) return *this;
        destroyTree(root); root = other.root; other.root = nullptr;
        return *this;
    }
    // рекурсивное удаление всего поддеррева
    void BSTree::destroyTree(Node* node)
    {
        if (node == nullptr) return;
        destroyTree(node->left); destroyTree(node->right);
        delete node;
    }
    // рекурсивное копирование поддерева
    BSTree::Node* BSTree::copyTree(Node* node)
    {
        if (node == nullptr) return nullptr;
        Node* copy = new Node(node->value);
        copy->left = copyTree(node->left);
        copy->right = copyTree(node->right);
        return copy;
    }
    // рекурсивно ищем место и создаём узел
    BSTree::Node* BSTree::insertNode(Node* node, int value)
    {
        if (node == nullptr) return new Node(value); // нашли место - создаём
        if (value < node->value) node->left = insertNode(node->left, value);
        else if (value > node->value) node->right = insertNode(node->right, value);
        // равные значения игнорируем (y bst все значения уникальны)
        return node;
    }
    void BSTree::insert(int value) {root = insertNode(root, value);}
    // поиск
    bool BSTree::findNode(Node* node, int value) const
    {
        if (node == nullptr) return false;
        if (value == node->value) return true;
        if (value < node->value) return findNode(node->left, value);
        return findNode(node->right, value);
    }
    bool BSTree::find(int value) const {return findNode(root, value);}
    // ищем минимум в поддереве (идём влево до упора)
    BSTree::Node* BSTree::findMin(Node* node) const
    {
        while (node!=nullptr && node->left!=nullptr) node = node->left;
        return node;
    }
    // удаление узла
    BSTree::Node* BSTree::removeNode(Node* node, int value)
    {
        if (node == nullptr) return nullptr; // нет узлов
        // ищем нужный узел
        if (value < node->value) node->left = removeNode(node->left, value);
        else if (value > node->value) node->right = removeNode(node->right, value);
        else // нашли нужный узел для удаления
        {
            if (node->left == nullptr && node->right == nullptr) {delete node; return nullptr;}
            if (node->left == nullptr) {Node* right = node->right; delete node; return right;}
            if (node->right == nullptr) {Node* left = node->left; delete node; return left;}
            // два узла - берем минимум справа (преемник)
            Node* successor = findMin(node->right);
            node->value = successor->value;
            node->right = removeNode(node->right, successor->value);
        }
        return node;
    }
    void BSTree::remove(int value) {root = removeNode(root, value);}
    void BSTree::clear() {destroyTree(root);root = nullptr;}
    // обходы - пишут в поток
    // прямой : корень -> левое -> правое
    void BSTree::preOrder(Node* node, ostream& os) const
    {
        if (node == nullptr) return;
        os << node->value << " ";
        preOrder(node->left, os); preOrder(node->right, os);
    }
    // симметричный: левое -> корень -> правое (даёт отсортированный порядок)
    void BSTree::inOrder(Node* node, ostream& os) const
    {
        if (node == nullptr) return;
        inOrder(node->left, os);
        os << node->value << " ";
        inOrder(node->right, os);
    }
    // обратный: левое -> правое -> корень
    void BSTree::postOrder(Node* node, ostream& os) const
    {
        if (node == nullptr) return;
        postOrder(node->left, os); postOrder(node->right, os);
        os << node->value << " ";
    }
    // публичные обёртки
    void BSTree::printPreOrder(ostream& os) const {preOrder(root, os);}
    void BSTree::printInOrder(ostream& os) const {inOrder(root, os);}
    void BSTree::printPostOrder(ostream& os) const {postOrder(root, os);}
    // файлы
    // для сохранения используем прямой обход
    void BSTree::saveNode(Node* node, ostream& os) const
    {
        if (node == nullptr) return;
        os << node->value << " ";
        saveNode(node->left, os); saveNode(node->right, os);
    }
    void BSTree::saveToFile(const string& filename) const
    {
        ofstream fout(filename);
        if (!fout.is_open()) throw runtime_error("BSTree: не могу открыть файл для записи");
        saveNode(root, fout);
        fout.close();
    }
    void BSTree::loadFromFile(const string &filename)
    {
        ifstream fin(filename);
        if (!fin.is_open()) throw runtime_error("BSTree: не могу открыть файл для чтения");

        clear(); // старые данные очищаем

        int value; while (fin >> value) insert(value);
        fin.close();
    }
    // оператор вывода
    ostream& operator<<(ostream& os, const BSTree& tree)
    {
        tree.printInOrder(os); return os;
    }
}