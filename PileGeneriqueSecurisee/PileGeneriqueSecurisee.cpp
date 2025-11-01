#include <iostream>
#include <memory>
#include <stdexcept>
#include <iterator>
using namespace std;

class StackOverflow : public runtime_error
{
public:
    StackOverflow() : runtime_error("Erreur : Dépassement de la pile (StackOverflow)") {}
};

class StackUnderflow : public runtime_error
{
public:
    StackUnderflow() : runtime_error("Erreur : Pile vide (StackUnderflow)") {}
};

template <typename T>
class Stack
{
private:
    size_t capacity;
    size_t topIndex;
    unique_ptr<T[]> data;

public:
    explicit Stack(size_t cap = 10)
        : capacity(cap), topIndex(0), data(make_unique<T[]>(cap)) {}

    template <typename InputIt>
    Stack(InputIt begin, InputIt end)
    {
        capacity = distance(begin, end);
        topIndex = 0;
        data = make_unique<T[]>(capacity);
        for (auto it = begin; it != end; ++it)
            data[topIndex++] = *it;
    }

    void push(const T &value)
    {
        if (topIndex >= capacity)
            throw StackOverflow();
        data[topIndex++] = value;
    }

    void pop()
    {
        if (topIndex == 0)
            throw StackUnderflow();
        --topIndex;
    }

    const T &peek() const
    {
        if (topIndex == 0)
            throw StackUnderflow();
        return data[topIndex - 1];
    }

    bool empty() const
    {
        return topIndex == 0;
    }

    size_t size() const { return topIndex; }

    size_t getCapacity() const { return capacity; }
};

int main()
{
    try
    {
        cout << "=== Test 1 : Pile d'entiers ===" << endl;
        Stack<int> s(5);
        s.push(10);
        s.push(20);
        s.push(30);

        cout << "Sommet = " << s.peek() << endl; // 30
        s.pop();
        cout << "Sommet après pop = " << s.peek() << endl; // 20

        s.push(40);
        s.push(50);
        s.push(60);
        s.push(70);
    }
    catch (const exception &e)
    {
        cerr << e.what() << endl;
    }

    try
    {
        cout << "\n=== Test 2 : Initialisation via itérateurs ===" << endl;
        int arr[] = {1, 2, 3, 4, 5};
        Stack<int> s2(begin(arr), end(arr));
        cout << "Sommet = " << s2.peek() << endl;
        while (!s2.empty())
        {
            cout << "Pop : " << s2.peek() << endl;
            s2.pop();
        }
        s2.pop();
    }
    catch (const exception &e)
    {
        cerr << e.what() << endl;
    }

    try
    {
        cout << "\n=== Test 3 : Pile d'objets lourds ===" << endl;
        struct BigObject
        {
            int id;
            BigObject(int i = 0) : id(i) { cout << "Création " << id << endl; }
            ~BigObject() { cout << "Destruction " << id << endl; }
        };

        Stack<BigObject> objStack(3);
        objStack.push(BigObject(1));
        objStack.push(BigObject(2));
        objStack.push(BigObject(3));

        cout << "Fin du test — aucune fuite mémoire attendue (valgrind = clean)" << endl;
    }
    catch (const exception &e)
    {
        cerr << e.what() << endl;
    }

    return 0;
}
