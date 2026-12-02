// 요구사항.txt를 보고 이 파일을 처음부터 작성하세요
#pragma once
#include <exception>
#include <string>

namespace LeeDahae2449069{
    class bookException : public std::exception
    {
        private:
        std::string e;
        public: 
     bookException (const std::string& e="gg")
     : message{e} {}
        const get
    }
}


2. 예외클래스.h: 예외클래스를 인라인으로 정의합니다.
1의 본인이름학번의 네임스페이스 안에 클래스를 정의합니다.
예외클래스는 std::exception을 공개적으로 상속합니다.
private 멤버변수 std::string형
public
-생성자: std::string형 멤버변수를 초기화 (초기값도 넣어주기)
-const get 접근함수: std::string형 멤버변수를 리턴
