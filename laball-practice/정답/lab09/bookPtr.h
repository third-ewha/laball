#pragma once
#include <iostream>
#include "book.h"

namespace LeeDahae2449069
{
    class bookPtr
    {
        book* ptr{ nullptr }; // private 멤버변수: book형을 가리키는 포인터
    public:
        // 생성자: 동적 메모리 할당 (new)
        bookPtr(int d = 1, int p = 0) : ptr{ new book{ d, p } } { }

        // 소멸자: 동적 메모리 해제 (delete)
        ~bookPtr() { delete ptr; }

        // 복사생성자: 깊은 복사
        bookPtr(const bookPtr& copy)
        {
            ptr = copy.ptr ? new book{ *copy.ptr } : nullptr;
        }

        // 복사=연산자: 자기할당 검사 -> 기존 메모리 해제 -> 깊은 복사 -> *this 리턴
        bookPtr& operator=(const bookPtr& copy)
        {
            if (this != &copy)
            {
                delete ptr;
                ptr = copy.ptr ? new book{ *copy.ptr } : nullptr;
            }
            return *this;
        }

        // 이동생성자: 소유권 이전 (const 없음, noexcept)
        bookPtr(bookPtr&& move) noexcept
        {
            ptr = move.ptr;
            move.ptr = nullptr;
        }

        // 이동=연산자
        bookPtr& operator=(bookPtr&& move) noexcept
        {
            if (this != &move)
            {
                delete ptr;
                ptr = move.ptr;
                move.ptr = nullptr;
            }
            return *this;
        }

        // print: 가리키는 데이터가 있으면 출력, 없으면 no data (nullptr)
        void print() const
        {
            if (ptr != nullptr)
                std::cout << *ptr;
            else
                std::cout << "no data (nullptr)\n";
        }
    };
}
