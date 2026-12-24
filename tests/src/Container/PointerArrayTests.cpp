//
// Created by djaiz on 2026-09-22.
//
#include <catch2/catch_test_macros.hpp>
#include <memory>
#include <ml/Core/Container/PointerArray.h>

namespace ml {

namespace {

struct Counted {
    explicit Counted(int* alive) : mAlive(alive) { ++*mAlive; }
    ~Counted() { --*mAlive; }

    int* mAlive;
};

}

TEST_CASE("PointerArray move assignment frees the pointers it had") {
    int alive = 0;
    {
        ml::PointerArray<Counted> array(2);
        array.emplace(0, &alive);
        array.emplace(1, &alive);

        ml::PointerArray<Counted> other(1);
        other.emplace(0, &alive);
        Counted* moved = other[0];

        array = std::move(other);

        REQUIRE(alive == 1);
        REQUIRE(array.size() == 1);
        REQUIRE(array[0] == moved);
        REQUIRE(other.size() == 0);
    }
    REQUIRE(alive == 0);
}

TEST_CASE("PointerArray set takes the ownership of a unique_ptr") {
    int alive = 0;
    {
        ml::PointerArray<Counted> array(1);
        array.emplace(0, &alive);

        std::unique_ptr<Counted> item = std::make_unique<Counted>(&alive);
        Counted* taken = item.get();
        array.set(0, std::move(item));

        REQUIRE(alive == 1);
        REQUIRE(array[0] == taken);
        REQUIRE(item == nullptr);

        array.set(0, nullptr);
        REQUIRE(alive == 0);
    }
    REQUIRE(alive == 0);
}

}
