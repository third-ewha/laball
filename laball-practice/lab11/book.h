#pragma once // 헤더가드: 여러 번 include 해도 문제 없음
#include <iostream>
#include <string>
#include <cstdlib> // std::exit

// 실습 11 시작 상태: 실습 11 지침대로 input, >>, print, << 를 바꾸는 게 이번 할 일
namespace LeeDahae2449069
{
    class book
    {
        // private:
        std::string title; // 제목 (띄어쓰기 없이 한 단어)
        int id;            // id: 1~1000
        int price;         // price: 0~50000
        void testID()
        {
            if (id < 1 || id > 1000)
            {
                std::cout << "invalid book ID\n";
                std::exit(1);
            }
        }
        void testPrice()
        {
            if (price < 0 || price > 50000)
            {
                std::cout << "invalid book price\n";
                std::exit(1);
            }
        }
    public:
        book(const std::string& t = "no title yet", int d = 1, int p = 0)
            : title{ t }, id{ d }, price{ p }
        {
            testID(); testPrice();
        }

        void input()
        {
            std::cout << "Enter book title: ";
            std::cin >> title;
            std::cout << "Enter book ID: ";
            std::cin >> id; testID();
            std::cout << "Enter book price: ";
            std::cin >> price; testPrice();
        }
        void setTitle(const std::string& t) { title = t; }
        void setID(int d) { id = d; testID(); }
        void setPrice(int p) { price = p; testPrice(); }

        void print() const
        {
            std::cout << title << "(" << id << "): " << price << " won\n";
        }
        const std::string& getTitle() const { return title; }
        int getID() const { return id; }
        int getPrice() const { return price; }

        book operator++() { return book{ title, id, ++price }; }    // 전위++: price만 증가
        book operator++(int) { return book{ title, id, price++ }; } // 후위++

        friend std::ostream& operator<<(std::ostream& os, const book& b)
        {
            os << b.title << "(" << b.id << "): " << b.price << " won\n";
            return os;
        }
        friend std::istream& operator>>(std::istream& is, book& b)
        {
            std::cout << "Enter book title: ";
            is >> b.title;
            std::cout << "Enter book ID: ";
            is >> b.id; b.testID();
            std::cout << "Enter book price: ";
            is >> b.price; b.testPrice();
            return is;
        }
        friend bool operator==(const book& b1, const book& b2)
        {
            return b1.title == b2.title && b1.id == b2.id && b1.price == b2.price;
        }
        friend int operator+(const book& b1, const book& b2)
        {
            return b1.price + b2.price;
        }
    };
}
