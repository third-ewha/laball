#include <iostream>
#include <memory>  // unique_ptr, shared_ptr, weak_ptr, make_unique, make_shared
#include <utility> // std::move
#include "bookPtr.h"

int main()
{
    using namespace std;
    using namespace LeeDahae2449069;

    // 원하는 값으로 bookPtr형 객체1 생성, 출력
    bookPtr p1{ 7, 7000 };
    cout << "p1: "; p1.print();

    // 객체1 값으로 객체2 생성, 출력 (복사생성자)
    bookPtr p2{ p1 };
    cout << "p2: "; p2.print();

    // 객체2를 이동시켜 객체3 생성, 객체2와 객체3 출력 (이동생성자)
    bookPtr p3{ std::move(p2) };
    cout << "p2: "; p2.print();
    cout << "p3: "; p3.print();

    // 객체2에 객체3을 이동시켜 할당 (이동=연산자)
    p2 = std::move(p3);
    // 객체3에 객체2를 복사할당 (복사=연산자)
    p3 = p2;
    cout << "p2: "; p2.print();
    cout << "p3: "; p3.print();

    // unique_ptr
    unique_ptr<bookPtr> up1;                     // unique_ptr 객체1 선언 (nullptr)
    auto up2{ make_unique<bookPtr>(2, 20000) };  // unique_ptr 객체2 선언 + make_unique로 초기화
    up1 = std::move(up2);                        // 객체1에 객체2를 이동
    cout << "up1: "; up1->print();               // 객체1이 가리키는 값 출력

    // shared_ptr, weak_ptr
    auto sp1{ make_shared<bookPtr>(1, 10000) };  // shared_ptr 객체1 선언 + 원하는 값으로 초기화
    shared_ptr<bookPtr> sp2{ sp1 };              // shared_ptr 객체2를 객체1로 초기화
    cout << "sp1.use_count(): " << sp1.use_count() << '\n';
    cout << "sp2.use_count(): " << sp2.use_count() << '\n';

    weak_ptr<bookPtr> wp1{ sp1 };                // weak_ptr 객체1을 shared_ptr 객체1로 초기화
    cout << "sp1.use_count(): " << sp1.use_count() << '\n';
    cout << "sp2.use_count(): " << sp2.use_count() << '\n';

    sp1.reset();                                 // shared_ptr 객체1 reset
    cout << "sp1.use_count(): " << sp1.use_count() << '\n';
    cout << "sp2.use_count(): " << sp2.use_count() << '\n';

    if (!wp1.expired())                          // expired가 아니면 (메모리가 있으면)
    {
        sp1 = wp1.lock();                        // lock한 값을 shared_ptr 객체1에 할당
        cout << "sp1.use_count(): " << sp1.use_count() << '\n';
        cout << "sp2.use_count(): " << sp2.use_count() << '\n';
    }

    return 0;
}
