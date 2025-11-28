#include <gtest/gtest.h>
#include "list.h"
#include "memory_resource.h"

class LinkedListTest : public ::testing::Test {
protected:
    void SetUp() override {

    int_list = std::make_unique<LinkedList<int>>(std::pmr::get_default_resource());
    person_list = std::make_unique<LinkedList<Person>>(std::pmr::get_default_resource());
    }
    
    void TearDown() override {
        int_list.reset();
        person_list.reset();
    }
    
    struct Person {
        std::string name;
        int age;
        
        Person(const std::string& n = "", int a = 0) : name(n), age(a) {}
        
        bool operator==(const Person& other) const {
            return name == other.name && age == other.age;
        }
    };
    
    std::unique_ptr<LinkedList<int>> int_list;
    std::unique_ptr<LinkedList<Person>> person_list;
};

// Тесты для простых типов (int)
TEST_F(LinkedListTest, DefaultConstructor) {
    EXPECT_TRUE(int_list->empty());
    EXPECT_EQ(int_list->begin(), int_list->end());
}

TEST_F(LinkedListTest, PushBackAndFront) {
    int_list->push_back(1);
    int_list->push_back(2);
    int_list->push_front(0);
    
    EXPECT_FALSE(int_list->empty());
    
    auto it = int_list->begin();
    EXPECT_EQ(*it, 0);
    ++it;
    EXPECT_EQ(*it, 1);
    ++it;
    EXPECT_EQ(*it, 2);
}

TEST_F(LinkedListTest, EmplaceBackAndFront) {
    int_list->emplace_back(1);
    int_list->emplace_back(2);
    int_list->emplace_front(0);
    
    auto it = int_list->begin();
    EXPECT_EQ(*it, 0);
    ++it;
    EXPECT_EQ(*it, 1);
    ++it;
    EXPECT_EQ(*it, 2);
}

TEST_F(LinkedListTest, PopBackAndFront) {
    int_list->push_back(1);
    int_list->push_back(2);
    int_list->push_back(3);
    
    int_list->pop_front();
    EXPECT_EQ(*int_list->begin(), 2);
    
    int_list->pop_back();
    auto it = int_list->begin();
    EXPECT_EQ(*it, 2);
    ++it;
    EXPECT_EQ(it, int_list->end());
}

TEST_F(LinkedListTest, Clear) {
    int_list->push_back(1);
    int_list->push_back(2);
    int_list->push_back(3);
    
    EXPECT_FALSE(int_list->empty());
    
    int_list->clear();
    EXPECT_TRUE(int_list->empty());
    EXPECT_EQ(int_list->begin(), int_list->end());
}

TEST_F(LinkedListTest, ComplexTypeEmplace) {
    person_list->emplace_back("Alice", 25);
    person_list->emplace_front("Bob", 30);
    person_list->emplace_back("Charlie", 35);
    
    EXPECT_FALSE(person_list->empty());
    
    auto it = person_list->begin();
    EXPECT_EQ(*it, Person("Bob", 30));
    ++it;
    EXPECT_EQ(*it, Person("Alice", 25));
    ++it;
    EXPECT_EQ(*it, Person("Charlie", 35));
}

TEST_F(LinkedListTest, ComplexTypePush) {
    person_list->push_back(Person("Alice", 25));
    person_list->push_front(Person("Bob", 30));
    
    auto it = person_list->begin();
    EXPECT_EQ(*it, Person("Bob", 30));
    ++it;
    EXPECT_EQ(*it, Person("Alice", 25));
}

TEST_F(LinkedListTest, IteratorOperations) {
    int_list->push_back(1);
    int_list->push_back(2);
    int_list->push_back(3);
    
    auto it1 = int_list->begin();
    auto it2 = int_list->begin();
    
    EXPECT_EQ(it1, it2);
    EXPECT_FALSE(it1 != it2);
  
    ++it1;
    EXPECT_NE(it1, it2);
    
    auto it3 = it2++;
    EXPECT_EQ(*it3, 1);
    EXPECT_EQ(*it2, 2);
}

TEST_F(LinkedListTest, MoveOperations) {
    int_list->push_back(1);
    int_list->push_back(2);
    int_list->push_back(3);
    
    LinkedList<int> moved_list = std::move(*int_list);
    
    EXPECT_TRUE(int_list->empty());
    EXPECT_FALSE(moved_list.empty());
    
    auto it = moved_list.begin();
    EXPECT_EQ(*it++, 1);
    EXPECT_EQ(*it++, 2);
    EXPECT_EQ(*it++, 3);
}

TEST_F(LinkedListTest, CustomMemoryResource) {
    MemoryResource custom_memory(1024);
    LinkedList<int> custom_list(&custom_memory);
    
    for (int i = 0; i < 5; ++i) {
        custom_list.emplace_back(i);
    }
    
    int expected = 0;
    for (const auto& val : custom_list) {
        EXPECT_EQ(val, expected++);
    }
}

TEST_F(LinkedListTest, EdgeCases) {
    EXPECT_NO_THROW(int_list->pop_front());
    EXPECT_NO_THROW(int_list->pop_back());
    
    int_list->push_back(42);
    EXPECT_EQ(*int_list->begin(), 42);
    
    int_list->pop_front();
    EXPECT_TRUE(int_list->empty());
    
    int_list->emplace_back(100);
    EXPECT_EQ(*int_list->begin(), 100);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}