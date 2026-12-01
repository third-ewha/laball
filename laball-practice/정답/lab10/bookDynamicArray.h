#pragma once
#include <iostream>
#include <cstdlib> // std::exit
#include "book.h"

namespace LeeDahae2449069
{
    class bookDynamicArray
    {
        int n{ };            // 크기를 나타내는 int형 n
        book* a{ nullptr };  // book형을 가리키는 포인터 (동적 배열)
    public:
        // 생성자: 크기 m만큼 동적 배열 할당
        bookDynamicArray(int m = 10) : n{ m }, a{ new book[n] } { }

        // 소멸자: 배열이니까 delete[]
        ~bookDynamicArray() { delete[] a; }

        // 복사생성자: 깊은 복사 (새 배열 만들고 원소 하나씩 복사)
        bookDynamicArray(const bookDynamicArray& copy) : n{ copy.n }
        {
            if (copy.a != nullptr)
            {
                a = new book[n];
                for (int i = 0; i < n; ++i)
                    a[i] = copy.a[i];
            }
            else
                a = nullptr;
        }

        // 복사=연산자
        bookDynamicArray& operator=(const bookDynamicArray& copy)
        {
            if (this != &copy) // 자기할당 검사
            {
                n = copy.n;
                delete[] a;
                if (copy.a != nullptr)
                {
                    a = new book[n];
                    for (int i = 0; i < n; ++i)
                        a[i] = copy.a[i];
                }
                else
                    a = nullptr;
            }
            return *this;
        }

        // 이동생성자: 소유권 이전, 원래 객체는 비워둠
        bookDynamicArray(bookDynamicArray&& move) noexcept
            : n{ move.n }, a{ move.a }
        {
            move.n = 0;
            move.a = nullptr;
        }

        // 이동=연산자
        bookDynamicArray& operator=(bookDynamicArray&& move) noexcept
        {
            if (this != &move)
            {
                delete[] a;
                n = move.n;
                a = move.a;
                move.n = 0;
                move.a = nullptr;
            }
            return *this;
        }

        // []연산자 오버로딩: 읽고 쓸 수 있게 참조(&)로 리턴
        book& operator[](int index)
        {
            if (index < n)
                return a[index];
            else
            {
                std::cout << "Illegal index\n";
                std::exit(1);
            }
        }

        // printAll: 배열이 있을 경우 순차적으로 출력
        void printAll() const
        {
            if (a != nullptr)
            {
                for (int i = 0; i < n; ++i)
                    std::cout << a[i];
            }
            else
                std::cout << "no data (nullptr)\n";
        }
    };
}
