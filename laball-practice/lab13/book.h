#pragma once // 헤더가드: 여러 번 include 해도 문제 없음
#include <iostream>
#include <string>
#include <cstdlib> // std::exit
 클래스1.h: 지난 실습에서 만든 클래스에 다음을 추가
//print함수를 가상으로
//getprice도 가상으로 만들기
// -가상소멸자 virtual ~book default 
// virtual ~book() =default
// virtual ~book()= default
// virtual ~book()= default
// virtual ~book()=default
namespace LeeDahae2449069
{
    class book
    {
    protected: // ★실습12: private을 protected로 (파생 클래스에서 직접 접근 가능)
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
-가상소멸자 

        // (실습11) 매개변수 std::istream&, 기본값 std::cin
        void input(std::istream& is = std::cin)
        {
            std::cout << "Enter book title: ";
            is >> title;
            std::cout << "Enter book ID: ";
            is >> id; testID();
            std::cout << "Enter book price: ";
            is >> price; testPrice();
        }
        void setTitle(const std::string& t) { title = t; }
        void setID(int d) { id = d; testID(); }
        void setPrice(int p) { price = p; testPrice(); }

        // (실습11) 매개변수 std::ostream&, 기본값 std::cout
        //          공백채움문자 설정(fill) + 출력폭 설정(width)
    //   virtual   
      void print(std::ostream& os = std::cout) const
        {
            os << title << "(";
            os.fill('0');  // 빈칸을 '0'으로 채움
            os.width(4);   // 출력폭 4칸 (바로 다음 출력 1번만 적용)
            os << id << "): ";
            os.fill(' ');  // 채움문자 다시 공백으로
            os << price << " won\n";
        }
        const std::string& getTitle() const { return title; }
        int getID() const { return id; }
        int getPrice() const { return price; }

        book operator++() { return book{ title, id, ++price }; }    // 전위++: price만 증가
        book operator++(int) { return book{ title, id, price++ }; } // 후위++

        // (실습11) 출력연산자<< 는 print 함수를 이용
        friend std::ostream& operator<<(std::ostream& os, const book& b)
        {
            b.print(os);
            return os;
        }
        // (실습11) 입력연산자>> 는 input 함수를 이용
        friend std::istream& operator>>(std::istream& is, book& b)
        {
            b.input(is);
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
