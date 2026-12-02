#include "student.h"
#include "studentPtr.h"
#include <memory>
#include <iostream>

int main()
{
    using namespace hongyejin2649058;

    studentPtr sp1{ student{"Hong", 2649058, 100}};
    studentPtr sp2{sp1};
    studentPtr sp3{std::move(sp2)}; //sp2는 nullptr
    sp2.print();
    sp3.print();
    sp2 = std::move(sp3);
    sp3 = sp2;

    std::unique_ptr<studentPtr> up1; //동적 할당된 객체의 소유권을 독점적으로 갖는 스마트 포인터
    std::unique_ptr<studentPtr> up2{ std::make_unique<studentPtr>(student{"Lee", 1234567, 50})};
    //studentPtr 객체를 동적 메모리에 생성하고, 그 객체를 up2가 독점적으로 관리하는 것

    up1 = std::move(up2);
    up1->print();

    std::shared_ptr<studentPtr> shp1{ std::make_shared<studentPtr>(student{"Park", 2345678, 80})};
    //여러 포인터가 하나의 객체를 함께 소유하는 스마트 포인터
    std::cout << shp1.use_count() << std::endl; //1
    std::shared_ptr<studentPtr> shp2{ shp1 };
    std::cout << shp1.use_count() << " " << shp2.use_count() << std::endl; // 2 2

    std::weak_ptr<studentPtr> wp1{shp1};
    //객체를 소유하지 않고, 객체가 존재하는지 관찰하는 스마트 포인터
    std::cout << shp1.use_count() << " "<< shp2.use_count() << std::endl; // 2 2

    shp1.reset(); 
    std::cout << shp1.use_count() << " "<< shp2.use_count() << std::endl; // 0 1

    if (!wp1.expired()) //shp2가 남아있기에 객체 아직 소유
        shp1 = wp1.lock();
    std::cout << shp1.use_count() << " "<< shp2.use_count() << std::endl; //2 2
    //lock()을 실행하면 새로운 shared_ptr이 만들어지므로 참조 횟수가 증가

    return 0;
}
