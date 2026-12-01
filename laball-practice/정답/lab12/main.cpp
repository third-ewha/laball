#include <iostream>
#include <string>
#include <sstream> // stringstream
#include <fstream> // fstream
#include "eBook.h"

namespace LeeDahae2449069
{
    // 리턴 없음, iostream 객체를 참조전달 매개변수로
    void parsingEBook(std::iostream& ios)
    {
        eBook e;
        ios >> e;                     // iostream 객체에서 eBook 멤버 값 읽기
        ios.clear();                  // 상태플래그 리셋 (goodbit으로)
        ios.seekp(0, std::ios::end);  // 맨 끝에서부터 쓰겠다 (seekp)
        ios << e;                     // 읽은 값을 써주기
    }
}

int main()
{
    using namespace std;
    using namespace LeeDahae2449069;

    // 객체1 생성, set함수로 값 넣기, print로 출력
    eBook e1;
    e1.setTitle("title1");
    e1.setID(1);
    e1.setPrice(10000);
    e1.setRate(70);
    e1.print();

    // 원하는 값으로 객체2 생성, 출력연산자로 출력
    eBook e2{ "title2", 2, 20000, 80 };
    cout << e2;

    // stringstream
    stringstream ss;                    // stringstream 객체 선언
    string s{ "title3 3 30000 50" };    // eBookio.txt의 값으로 초기화
    ss << s << '\n';                    // stringstream에 string 써주기
    parsingEBook(ss);                   // 함수 호출
    cout << '\n' << ss.str();           // stringstream 버퍼값 출력

    // fstream
    fstream fs{ "eBookio.txt" };        // fstream 선언 + 파일 연결
    if (fs.fail())                      // 파일을 잘 읽었는지 체크
    {
        cout << "open file failed.\n";
        exit(1);
    }
    parsingEBook(fs);                   // 함수 호출
    fs.close();

    return 0;
}
