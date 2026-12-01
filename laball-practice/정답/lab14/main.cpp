#include <iostream>
#include "eBook.h" // eBook.h -> book.h -> bookException.h

int main()
{
    using namespace std;
    using namespace LeeDahae2449069;

    try
    {
        // try구문 안에서 객체를 입력받고, 출력하는 테스트
        book b;
        cin >> b;           // 잘못된 값이면 testID/testPrice에서 throw
        cout << b;

        eBook eb;
        cin >> eb;          // 잘못된 값이면 testRate에서 throw
        cout << eb;
    }
    catch (const bookException& e)      // 예외 클래스를 잡기
    {
        cerr << e.getMessage() << '\n'; // cerr로 메시지를 콘솔창에 출력
    }
    cout << "End of program.\n";        // catch 다음 줄부터 계속 실행됨

    return 0;
}
