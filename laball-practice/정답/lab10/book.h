#pragma once // 헤더가드: 여러 번 include 해도 문제 없음
#include <iostream>
#include <cstdlib> // std::exit

namespace LeeDahae2449069
{
    class book
    {
        // private: (class는 아무것도 안 쓰면 private)
        int ID;    // id: 1~1000
        int Price; // price: 0~50000
        void testID()
        {
            if (ID < 1 || ID > 1000)
            {
                std::cout << "invalid book ID\n";
                std::exit(1);
            }
        }
        void testPrice()
        {
            if (Price < 0 || Price > 50000)
            {
                std::cout << "invalid book Price\n";
                std::exit(1);
            }
        }
    public:
        book(int d = 1, int p = 0) : ID{ d }, Price{ p }
        {
            testID(); testPrice();
        }
        void input()
        {
            std::cout << "enter book ID:";
            std::cin >> ID; testID();
            std::cout << "enter book Price:";
            std::cin >> Price; testPrice();
        }
        void setID(int d) { ID = d; testID(); }
        void setPrice(int p) { Price = p; testPrice(); }
        void print() const
        {
            std::cout << ID << ", " << Price << "won\n";
        }
        int getID() const { return ID; }
        int getPrice() const { return Price; }

        book operator++() { return book{ ID, ++Price }; }    // 전위++: price만 증가
        book operator++(int) { return book{ ID, Price++ }; } // 후위++

        friend std::ostream& operator<<(std::ostream& os, const book& b)
        {
            os << b.ID << ", " << b.Price << "won\n";
            return os;
        }
        friend std::istream& operator>>(std::istream& is, book& b)
        {
            std::cout << "enter book ID:";
            is >> b.ID; b.testID();
            std::cout << "enter book Price:";
            is >> b.Price; b.testPrice();
            return is;
        }
        friend bool operator==(const book& b1, const book& b2)
        {
            return b1.ID == b2.ID && b1.Price == b2.Price;
        }
        friend int operator+(const book& b1, const book& b2)
        {
            return b1.Price + b2.Price;
        }
    }; // class 정의 끝에는 세미콜론!
}
