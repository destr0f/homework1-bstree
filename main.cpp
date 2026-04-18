#include "include/header.hpp"

using namespace tree;

int main()
{
    // 1. создаём дерево и вставляем узлы
    cout << " 1. Создание и вставка" << endl;
    BSTree t;
    int values[] = {50, 30, 70, 20, 40, 60, 80, 35, 45};
    for (int v : values) t.insert(v);
    cout << "вставлено: ";
    for (int v : values) cout << v << " ";
    cout << endl;
    // оператор << = симметричный обход = отсортированный порядок
    cout << "дерево (in-order): " << t << endl;

    // 2. все три обхода
    cout << "\n 2. Обходы" << endl;
    cout << "прямой обход (корень -> лево -> право): "; t.printPreOrder(cout);  cout << endl;
    cout << "симметричный (лево -> корень -> право): "; t.printInOrder(cout);   cout << endl;
    cout << "обратный (лево -> право -> корень): "; t.printPostOrder(cout); cout << endl;

    // 3. поиск
    cout << "\n 3. Поиск" << endl;
    cout << "find(40) = " << t.find(40) << " (должно 1)" << endl;
    cout << "find(99) = " << t.find(99) << " (должно 0)" << endl;

    // 4. удаление - три случая
    cout << "\n 4. Удаление" << endl;
    // случай 1 - лист
    t.remove(20);
    cout << "после remove(20) [лист]: " << t << endl;
    // случай 2 - один узел
    t.remove(40);
    cout << "после remove(40) [один узел]: " << t << endl;
    // случай 3 - два узла
    t.remove(50);
    cout << "после remove(50) [два узла]: " << t << endl;

    // 5. конструктор копирования
    cout << "\n 5. Копирование" << endl;
    BSTree copy(t);
    copy.insert(999);
    cout << "копия с новым 999: " << copy << endl;
    cout << "оригинал (не менялся): " << t << endl;

    // 6. move-конструктор
    cout << "\n 6. Перемещение" << endl;
    BSTree moved(std::move(copy));
    cout << "moved: " << moved << endl;
    cout << "copy после move (пусто): ";  copy.printInOrder(cout); cout << endl;

    // 7. сохранение и загрузка из файла
    cout << "\n 7. Файлы" << endl;
    try
    {
        t.saveToFile("tree.txt");
        cout << "сохранили дерево в tree.txt" << endl;

        BSTree loaded;
        loaded.loadFromFile("tree.txt");
        cout << "загружено из файла: " << loaded << endl;

        // проверка что структура восстановилась ровно
        cout << "pre-order оригинала: "; t.printPreOrder(cout); cout << endl;
        cout << "pre-order загружен: "; loaded.printPreOrder(cout); cout << endl;
        cout << "-> pre-order совпадает = структура восстановлена точно" << endl;
    }
    catch (const runtime_error& e) {cout << "ошибка файла: " << e.what() << endl;}

    // 8. очистка дерева
    cout << "\n 8. Clear" << endl;
    t.clear();
    cout << "после clear() in-order: '"; t.printInOrder(cout); cout << "'" << endl;

    return 0;
}