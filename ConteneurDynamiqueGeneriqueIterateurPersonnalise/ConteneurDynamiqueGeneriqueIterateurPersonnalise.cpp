#include <iostream>
#include <string>
#include <stdexcept>
using namespace std;

template <typename T>
class ArrayDyn
{
private:
    T* data;
    size_t capacite;
    size_t taille;

    void redemontioner(size_t cap)
    {
        T* nouvelleData = new T[cap];
        for (size_t i = 0; i < taille; i++)
        {
            nouvelleData[i] = data[i];
        }
        delete[] data;
        data = nouvelleData;
        capacite = cap;
    }

public:

    class Iterator
    {
    private:
        T *ptr;

    public:
        Iterator(T *p) : ptr(p) {}
        T &operator*() const { return *ptr; }
        Iterator &operator++()
        {
            ++ptr;
            return *this;
        }
        Iterator &operator--()
        {
            --ptr;
            return *this;
        }
        bool operator!=(const Iterator &autre) const { return ptr != autre.ptr; }
    };

    ArrayDyn() : data(nullptr), capacite(0), taille(0) {}

    ArrayDyn(size_t capInit) : data(new T[capInit]), capacite(capacite), taille(0) {}

    ArrayDyn(const ArrayDyn &autre) : data(new T[autre.capacite]), capacite(autre.capacite), taille(autre.taille)
    {
        for (size_t i = 0; i < taille; i++)
        {
            data[i] = autre.data[i];
        }
    }

    ArrayDyn &operator=(const ArrayDyn &autre)
    {
        if (this != &autre)
        {
            delete[] data;
            capacite = autre.capacite;
            taille = autre.taille;
            data = new T[capacite];
            for (size_t i = 0; i < taille; i++)
            {
                data[i] = autre.data[i];
            }
        }
        return *this;
    }

    ~ArrayDyn()
    {
        delete[] data;
    }

    void push_back(const T &valeur)
    {
        if (taille == capacite)
        {
            redemontioner(capacite == 0 ? 1 : capacite * 2);
        }
        data[taille++] = valeur;
    }

    void pop_back()
    {
        if (taille == 0)
        {
            throw out_of_range("Le conteneur est vide");
        }
        taille--;
    }



    T& operator[](size_t index)
    {
        if (index >= taille)
            throw out_of_range("index hors limites");
        return data[index];
    }

    const T &operator[](size_t index) const
    {
        if (index >= taille)
            throw out_of_range("index hors limites");
        return data[index];
    }

    size_t size() const { return taille; }

    Iterator begin() { return Iterator(data); }
    Iterator end() { return Iterator(data + taille); }
};

class Point
{
private:
    int x, y;

public:
    Point(int a = 0, int b = 0) : x(a), y(b) {}
    friend ostream &operator<<(ostream &os, const Point &p)
    {
        return os << "(" << p.x << ", " << p.y << ")  ";
    }
};

int main()
{
    ArrayDyn<int> arrInt;
    for (int i = 0; i < 5; ++i)
        arrInt.push_back(i * 10);

    cout << "Contenu du ArrayDyn<int> : ";
    for (auto &e : arrInt)
        cout << e << " ";
    cout<<endl;
    ArrayDyn<string> arrStr;
    arrStr.push_back("Bonjour");
    arrStr.push_back("le");
    arrStr.push_back("monde");

    cout << "Contenu du ArrayDyn<string> : ";
    for (auto &s : arrStr)
        cout << s << " "; 
    cout << endl;

    ArrayDyn<Point> arrPoints;
    arrPoints.push_back(Point(1, 2));
    arrPoints.push_back(Point(3, 4));

    cout << "Contenu du ArrayDyn<Point> : ";
    for (auto &p : arrPoints)
        cout << p << " ";
    cout<< endl;

    return 0;
}
