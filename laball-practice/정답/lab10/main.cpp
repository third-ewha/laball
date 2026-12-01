#include <iostream>
#include <utility> // std::move
#include <vector>
#include "bookDynamicArray.h"

namespace LeeDahae2449069
{
    // 리턴 없음(void), 매개변수: bookDynamicArray형 std::vector (const 참조)
    void printVectorBookDynamicArray(const std::vector<bookDynamicArray>& v)
    {
        for (const auto& vi : v) // for구문으로 원소 하나씩
            vi.printAll();       // 원소의 printAll로 출력
        std::cout << "size: " << v.size() << ", capacity: " << v.capacity() << '\n';
    }
}

int main()
{
    using namespace std;
    using namespace LeeDahae2449069;

    // bookDynamicArray형 객체1,2,3 선언
    bookDynamicArray a1{ 3 }, a2, a3;

    // 객체1을 원하는 값으로 초기화 ([]연산자 이용), printAll 호출
    a1[0] = book{ 1, 10000 };
    a1[1] = book{ 2, 20000 };
    a1[2] = book{ 3, 30000 };
    cout << "a1:\n"; a1.printAll();

    // 객체2에 객체1을 복사 할당, 객체2 printAll
    a2 = a1;
    cout << "a2:\n"; a2.printAll();

    // 객체3에 객체2를 이동 할당, 객체2 printAll
    a3 = std::move(a2);
    cout << "a2:\n"; a2.printAll();

    // bookDynamicArray형 std::vector 선언, 출력 함수 호출
    vector<bookDynamicArray> v;
    printVectorBookDynamicArray(v);

    // push_back으로 객체1 복사 후 출력
    v.push_back(a1);
    printVectorBookDynamicArray(v);

    // push_back으로 객체1 이동 후 출력
    v.push_back(std::move(a1));
    printVectorBookDynamicArray(v);

    // 객체1에서 printAll 호출
    cout << "a1:\n"; a1.printAll();

    return 0;
}
