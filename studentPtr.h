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
        :sPtr{ new student{s} }{} //생성자, 동적으로 넣어주기
        ~studentPtr() {delete sPtr;} //소멸자, 생성자랑 비슷한 형태로 앞에 ~붙여주기 

//복사 생성자 구현
//기본 복사는 포인터가 가지고 있는 주소 자체를 복사해. 
//a가 메모리를 삭제하면 b도 같은 메모리를 가리키고 있으므로 문제가 생겨서 
//나중에 b가 메모리를 또 삭제하려고 하면 오류가 발생할 수 있음
//따라서 각 객체가 독립적인 메모리를 갖도록 깊은 복사(Deep Copy)를 구현하는 것
        
        studentPtr(const studentPtr& copy) //복사
        {
            std::cout << "copy constructor \n";
            sPtr = copy.sPtr ? new student{*copy.sPtr} : nullptr; //복사구문
        }

        studentPtr& operator=(const studentPtr& copy) //복사=연산자, studentPtr형
        {
            std::cout << "copy operator \n";
            if (this != &copy) //복사할 값과 같지 않다면 sPtr안에 있는 값 지우고 copy값 복사
            {
                delete sPtr;
                sPtr = copy.sPtr ? new student{*copy.sPtr} : nullptr;
            }
            
            return *this;
        }
        
        studentPtr(studentPtr&& move) noexcept //이동생성자
        {
            std::cout << "move constructor \n";
            sPtr = move.sPtr;
            move.sPtr = nullptr; //이동이니까 실행한 후에는 move는 nullptr
        }

        studentPtr& operator=(studentPtr&& move) noexcept //이동=연산자
        {
            std::cout << "move operator \n";
            if (this != &move)
            {
                delete sPtr;
                sPtr = move.sPtr;
                move.sPtr = nullptr;
            }

            return *this;
        }
        void print() const
        {
            if (sPtr != nullptr)
            {
                std::cout << "sPtr: ";
                std::cout << *sPtr;
            }
            else
                std::cout << "no data(nullptr)\n";
        }
    };
}