// 3. 클래스1Ptr.h: 클래스1Ptr 클래스 정의

// 1의 본인이름학번의 네임스페이스 안에 클래스를 정의하고 멤버함수들도 모두 인라인으로 구현합니다. 

// private 멤버변수 선언: 클래스1형을 가리키는 포인터

// public 멤버함수 정의

// -생성자, 소멸자, 복사생성자, 복사=연산자, 이동생성자, 이동=연산자

// -print: 멤버변수가 가리키는 데이터가 있을 경우 표준스트림으로 출력, 없으면 no data (nullptr) 출력
#pragma once
#include "student.h"

namespace hongyejin2649058
{
    class studentPtr
    {
        student* sPtr;
    public:
        studentPtr(const student& s = student{"name", 1234567, 0}) 
        :sPtr*{ new student{s} }{} //생성자, 동적으로 넣어주기
        ~studentPtr() {delete sPtr;} //소멸자, 생성자랑 비슷한 형태로 앞에 ~붙여주기 

        studentPtr(const studentPtr& copy) //복사 생성자 구현
        {
            std::cout << "copy constructor: \n";
            sPtr = copy.sPtr ? new student{*copy.sPtr} : nullptr;
        }

        studentPtr& operator=(const student& copy)
        {
            std::cout << "copy operator: \n";
            if (this != &copy)
            {
                delete sPtr;
                sPtr = copy.sPtr ? new student{*copy.sPtr} : nullptr;
            }
            
            return *this;
        }
    };
}