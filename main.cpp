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

    std::unique_ptr<studentPtr> up1;
    std::unique_ptr<studentPtr> up2{ std::make_unique<studentPtr>(student{"Lee", 1234567, 50})};

    up1 = std::move(up2);
    up1->print();

    std::shared_ptr<studentPtr> shp1{ std::make_shared<studentPtr>(student{"Park", 2345678, 80})};
    std::cout << shp1.use_count() << std::endl;
    std::shared_ptr<studentPtr> shp2{ shp1 };
    std::cout << shp1.use_count() << " " << shp2.use_count() << std::endl;

    std::weak_ptr<studentPtr> wp1{shp1};
    std::cout << shp1.use_count() << " "<< shp2.use_count() << std::endl;

    shp1.reset();
    std::cout << shp1.use_count() << " "<< shp2.use_count() << std::endl;

    if (!wp1.expired()) //shp2가 남아있기에 객체 아직 소유
        shp1 = wp1.lock();
    std::cout << shp1.use_count() << " "<< shp2.use_count() << std::endl;

    return 0;
}
// weak_ptr 객체1에서 expired 멤버함수를 호출하여 expired가 아니면 (메모리가 있으면)

// weak_ptr 객체1에서 lock 멤버함수를 호출한 값을 shared_ptr 객체1에 할당 후 

// shared_ptr 객체1에서 use_count 멤버함수 호출한 값을 출력

// shared_ptr 객체2에서 use_count 멤버함수 호출한 값을 출력