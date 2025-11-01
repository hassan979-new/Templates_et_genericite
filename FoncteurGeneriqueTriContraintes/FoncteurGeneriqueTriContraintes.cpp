#include <iostream>
#include <vector>
#include <string>
#include <functional>
#include <concepts>

template<typename T>
concept Sortable = requires(T a, T b) {
    { a < b } -> std::convertible_to<bool>;
};

template<Sortable T>
struct Asc {
    bool operator()(const T& a, const T& b) const {
        return a < b;
    }
};

template<Sortable T>
struct Desc {
    bool operator()(const T& a, const T& b) const {
        return a > b;
    }
};

template<Sortable T, typename Comp = Asc<T>>
void quickSort(std::vector<T>& v, Comp comp = Comp{}) {
    if (v.size() <= 1) return;

    T pivot = v[v.size() / 2];
    std::vector<T> left, right, equal;

    for (const auto& e : v) {
        if (comp(e, pivot)) left.push_back(e);
        else if (comp(pivot, e)) right.push_back(e);
        else equal.push_back(e);
    }

    quickSort(left, comp);
    quickSort(right, comp);

    v.clear();
    v.insert(v.end(), left.begin(), left.end());
    v.insert(v.end(), equal.begin(), equal.end());
    v.insert(v.end(), right.begin(), right.end());
}

struct Point {
    int x, y;
    bool operator<(const Point& other) const {
        return x < other.x;
    }
    bool operator>(const Point& other) const {
        return other < *this;
    }
    friend std::ostream& operator<<(std::ostream& os, const Point& p) {
        return os << "(" << p.x << "," << p.y << ")";
    }
};

template<typename T>
void afficher(const std::vector<T>& v) {
    for (const auto& e : v) std::cout << e << " ";
    std::cout << "\n";
}

int main() {
    std::vector<int> vi = {5, 1, 4, 2, 8};
    std::vector<std::string> vs = {"orange", "apple", "banana", "kiwi"};
    std::vector<Point> vp = {{3,1},{1,2},{2,3},{5,0}};

    std::cout << "Avant tri (int) : ";
    afficher(vi);
    quickSort(vi);
    std::cout << "Apres tri croissant (int) : ";
    afficher(vi);
    quickSort(vi, Desc<int>{});
    std::cout << "Apres tri decroissant (int) : ";
    afficher(vi);
    std::cout << "\n";

    std::cout << "Avant tri (string) : ";
    afficher(vs);
    quickSort(vs);
    std::cout << "Apres tri croissant (string) : ";
    afficher(vs);
    std::cout << "\n";

    std::cout << "Avant tri (Point) : ";
    afficher(vp);
    quickSort(vp);
    std::cout << "Apres tri croissant (Point) : ";
    afficher(vp);
    quickSort(vp, Desc<Point>{});
    std::cout << "Apres tri decroissant (Point) : ";
    afficher(vp);
}
