#pragma once
#include <exception> // std::exception
#include <string>

namespace LeeDahae2449069
{
    // std::exception을 공개적으로 상속하는 예외 클래스
    class bookException : public std::exception
    {
    private:
        std::string message; // private 멤버변수 std::string형
    public:
        // 생성자: std::string형 멤버변수 초기화 (초기값도 넣어주기)
        bookException(const std::string& theMessage = "book exception")
            : message{ theMessage } { }

        // const get 접근함수: std::string형 멤버변수를 리턴
        const std::string& getMessage() const { return message; }
    };
}
