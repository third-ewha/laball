#include <iostream>
#include <memory> // unique_ptr, shared_ptr, make_unique, make_shared
#include <vector>
#include "eBook.h"

int main()
{
    using namespace std;
    using namespace LeeDahae2449069;

    // -slicing problem
    cout << "The slicing problem:\n";
    eBook ve{ "title1", 10, 20000, 70 };      // eBook 객체를 원하는 값으로 초기화
    ve.print();
    book vb{ ve };                  // book 객체를 eBook 객체로 초기화
    vb.print();                     // rate가 잘려나감 (슬라이싱)

    // -slicing problem defeated (pointer)
    cout << "The slicing problem defeated (pointer):\n";
    eBook* pe{ &ve };               // eBook 객체를 가리키는 포인터
    pe->print();
    book* pb;                       // book을 가리키는 포인터 선언
    pb = pe;                        // eBook 포인터를 할당
    pb->print();                    // virtual이라 eBook::print 호출

    // -slicing problem defeated (dynamic)
    cout << "The slicing problem defeated (dynamic):\n";
    book* pdyn{ new eBook{ "title2", 20, 30000, 80 } }; // book 포인터에 eBook 동적할당
    pdyn->print();
    delete pdyn;                    // 동적할당 해제 (가상소멸자 덕분에 안전)

    // -slicing problem defeated (smart pointer)
    cout << "The slicing problem defeated (smart pointer):\n";
    unique_ptr<book> up{ make_unique<eBook>("title3", 30, 40000, 50) };
    up->print();
    shared_ptr<book> sp{ make_shared<eBook>("title4", 40, 45000, 60) };
    sp->print();

    // std::vector로 테스트 (객체형: 슬라이싱 발생)
    cout << "vector<book>:\n";
    vector<book> v;
    v.push_back(book{ "b1", 1, 10000 });       // 첫번째: book형
    v.push_back(eBook{ "e2", 2, 20000, 50 });  // 두번째: eBook형
    for (const auto& vi : v)
        vi.print();

    // 포인터변수
    cout << "vector<book*> (pointer):\n";
    book b1{ "b3", 3, 30000 };
    eBook e1{ "e4", 4, 40000, 70 };
    vector<book*> vp;
    vp.push_back(&b1);
    vp.push_back(&e1);
    for (const auto& vpi : vp)
        vpi->print();

    // 동적할당
    cout << "vector<book*> (dynamic):\n";
    vector<book*> vdyn;
    vdyn.push_back(new book{ "b5", 5, 5000 });
    vdyn.push_back(new eBook{ "e6", 6, 6000, 80 });
    for (const auto& vdi : vdyn)
        vdi->print();
    for (auto& vdi : vdyn)                 // 동적할당 해제
        delete vdi;

    // 스마트포인터
    cout << "vector<unique_ptr<book>> (smart pointer):\n";
    vector<unique_ptr<book>> vu;
    vu.push_back(make_unique<book>("b7", 7, 7000));
    vu.push_back(make_unique<eBook>("e8", 8, 8000, 50));
    for (const auto& vui : vu)
        vui->print();

    return 0;
}
