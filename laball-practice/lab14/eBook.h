#pragma once
#include <iostream>
#include <string>
#include <cstdlib> // std::exit
#include "book.h"
//include "bookException.h"
4. 클래스3.h: 지난 실습에서 만든 클래스에 다음을 변경
std::exit함수를 호출하는 부분을 예외클래스에 메시지를 넣어 던지게 변경
namespace LeeDahae2449069
{
    // book 클래스를 공개적으로(public) 상속하는 eBook 클래스
    class eBook : public book
    {
    private:
        double rate; // 추가한 멤버: 판매 비율 0~100 (%), 80이면 정가의 80%

        // 추가한 멤버의 조건이 맞지 않으면 프로그램 종료
        void testRate()
        {
            if (rate < 0 || rate > 100)
            {
                std::cout << "invalid eBook rate\n";
                std::exit(1);
            // 예외 클래스에 메시지를 넣어 던지게 변경
            //    throw bookException {"invalid book ID"};]
            // 그리고 북 익셉션 쓰니까 위에 인클루드
            }
        }
    public:
        // 생성자: 모든 멤버변수 초기화 + 기본값 + book 생성자 호출 + test 호출
        eBook(const std::string& t = "no title yet",
              int d = 1, int p = 0, double r = 80)
            : book{ t, d, p }, rate{ r }
        {
            testRate();
        }

        // 접근함수: 추가한 멤버 get, set
        double getRate() const { return rate; }
        void setRate(double r) { rate = r; testRate(); }

        // ★실습13: print 함수를 가상으로 (오버라이딩)
        //          title, id, price는 protected라서 직접 접근 가능
        virtual void print(std::ostream& os = std::cout) const override
        {
            os << title << "(";
            os.fill('0');
            os.width(4);
            os << id << "): ";
            os.fill(' ');
            os << price * rate / 100 << " won (eBook)\n";
        }

        // 출력연산자<<: print 함수를 이용
        friend std::ostream& operator<<(std::ostream& os, const eBook& e)
        {
            e.print(os);
            return os;
        }

        // 입력연산자>>: book 부분은 book의 input으로, rate는 직접 읽기
        friend std::istream& operator>>(std::istream& is, eBook& e)
        {
            e.input(is); // 상속받은 book의 input (title, id, price)
            std::cout << "Enter eBook rate: ";
            is >> e.rate; e.testRate();
            return is;
        }
    };
}
