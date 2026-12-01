#include <iostream>
#include <fstream> // ifstream, ofstream
#include <string>
#include <vector>
#include "book.h"

namespace LeeDahae2449069
{
    // 리턴 없음, 매개변수: std::ifstream&, std::ofstream& 2개
    void readWriteBookDataFile(std::ifstream& fin, std::ofstream& fout)
    {
        std::vector<book> v;                          // book형 std::vector 선언

        std::streambuf* origBuf{ std::cout.rdbuf() }; // 원래 버퍼 백업
        std::cout.rdbuf(nullptr);                     // cout 끊기: "enter ..." 안 보이게

        book b;
        while (fin >> b)                              // 파일 끝까지 읽기
            v.push_back(b);                           // vector에 넣기

        std::cout.rdbuf(origBuf);                     // cout 다시 연결

        for (const auto& vi : v)                      // 출력파일에 vector 출력
            fout << vi;
    }
}

int main()
{
    using namespace std;
    using namespace LeeDahae2449069;

    // 입력파일스트림 선언, 3의 텍스트파일 열기, 잘 열렸는지 확인
    ifstream fin{ "bookData.txt" };
    if (fin.fail())
    {
        cout << "Input file opening failed.\n";
        exit(1);
    }

    // 출력파일스트림 선언, 파일명은 표준스트림으로 입력받기, 잘 열렸는지 확인
    string fileName;
    cout << "Enter output file name: ";
    cin >> fileName;
    ofstream fout;
    fout.open(fileName);
    if (fout.fail())
    {
        cout << "Output file opening failed.\n";
        exit(1);
    }

    // 함수 호출
    readWriteBookDataFile(fin, fout);

    // 파일 닫기
    fin.close();
    fout.close();

    return 0;
}
