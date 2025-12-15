#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#define private public
#include "code.h"
#undef private



/*

TEST_CASE("Test03: Default Pet Constructor", "[3 points]") {
    INFO("Checking if the default pet constructor initializes elements correctly.");
    Pet pet;
    REQUIRE(pet.m_name == "Unknown");
    REQUIRE(pet.m_species == Species::DOG);
    REQUIRE(pet.m_hunger ==50);
    REQUIRE(pet.m_energy == 50);
    REQUIRE(pet.m_happiness == 50);
}


TEST_CASE("Test07: getWellBeingScore member function of Pet", "[4 points]") {
    INFO("Checking if the getWellBeingScore member function of Pet works properly.");
    Pet pet;
    pet.m_hunger = 60;
    pet.m_energy = 70;
    pet.m_happiness = 40;
    REQUIRE(pet.getWellBeingScore() == 49);
    pet.m_hunger = 61;
    pet.m_energy = 71;
    pet.m_happiness = 41;
    REQUIRE(pet.getWellBeingScore() == 49);
    pet.m_hunger = 61;
    pet.m_energy = 77;
    pet.m_happiness = 47;
    REQUIRE(pet.getWellBeingScore() == 53);
}


TEST_CASE("Test12: Default Owner Constructor", "[2 points]") {
    INFO("Checking if the default owner constructor initializes elements correctly.");
    Owner owner;
    REQUIRE(owner.m_name == "Unknown");
    REQUIRE(owner.m_pet_list == nullptr);
    REQUIRE(owner.m_num_of_pets == 0);
}


TEST_CASE("Test18: removePet function for Owner class", "[5 points]") {
    INFO("Checking if the removePet function works when the pet is in the list.");
    Pet pet1("Buddy", Species::DOG, 40, 60, 70);
    Pet pet2("Whiskers", Species::CAT, 30, 80, 75);
    Pet pet3("Tweety", Species::BIRD, 20, 50, 65);
    Pet pet4("Nemo", Species::FISH, 10, 90, 60);
    Owner owner1;
    owner1.m_name = "Good guy";
    owner1.m_num_of_pets = 4;
    owner1.m_pet_list = new Pet[owner1.m_num_of_pets] {};
    owner1.m_pet_list[0] = pet1;
    owner1.m_pet_list[1] = pet2;
    owner1.m_pet_list[2] = pet3;
    owner1.m_pet_list[3] = pet4;

    REQUIRE(owner1.removePet("Buddy"));
    REQUIRE(owner1.m_num_of_pets == 3);
    REQUIRE(owner1.m_pet_list[0].m_name == "Whiskers");
    REQUIRE(owner1.m_pet_list[1].m_name == "Tweety");
    REQUIRE(owner1.m_pet_list[2].m_name == "Nemo");
}


TEST_CASE("Test19: adoptPet function for Owner class - new pet", "[5 points]") {
    INFO("Checking if the adoptPet function works when the pet is not found in the list.");
    Owner owner1;
    Pet pet1("Buddy", Species::DOG, 40, 60, 70);
    REQUIRE(owner1.adoptPet(pet1));
    REQUIRE(owner1.m_num_of_pets == 1);
    REQUIRE(owner1.m_pet_list[0].m_name == "Buddy");
    REQUIRE(owner1.m_pet_list[0].m_species == Species::DOG);
    REQUIRE(owner1.m_pet_list[0].m_hunger == 40);
    REQUIRE(owner1.m_pet_list[0].m_energy == 60);
    REQUIRE(owner1.m_pet_list[0].m_happiness == 70);

    Pet pet2("Whiskers", Species::CAT, 30, 80, 75);
    REQUIRE(owner1.adoptPet(pet2));
    REQUIRE(owner1.m_num_of_pets == 2);
    REQUIRE(owner1.m_pet_list[1].m_name == "Whiskers");
    REQUIRE(owner1.m_pet_list[1].m_species == Species::CAT);
    REQUIRE(owner1.m_pet_list[1].m_hunger == 30);
    REQUIRE(owner1.m_pet_list[1].m_energy == 80);
    REQUIRE(owner1.m_pet_list[1].m_happiness == 75);

    Pet pet3("Tweety", Species::BIRD, 20, 50, 65);
    REQUIRE(owner1.adoptPet(pet3));
    REQUIRE(owner1.m_num_of_pets == 3);
    REQUIRE(owner1.m_pet_list[2].m_name == "Tweety");
    REQUIRE(owner1.m_pet_list[2].m_species == Species::BIRD);
    REQUIRE(owner1.m_pet_list[2].m_hunger == 20);
    REQUIRE(owner1.m_pet_list[2].m_energy == 50);
    REQUIRE(owner1.m_pet_list[2].m_happiness == 65);
}


TEST_CASE("Test22: transferPetTo function for Owner class - valid", "[7 points]") {
    INFO("Checking if the transferPetTo function works when the pet is in the list and not in the other owner's list.");
    Owner owner1;
    Pet pet1("Buddy", Species::DOG, 40, 60, 70);
    Pet pet2("Whiskers", Species::CAT, 30, 80, 75);
    owner1.m_pet_list = new Pet[2];
    owner1.m_num_of_pets = 2;
    owner1.m_pet_list[0] = pet1;
    owner1.m_pet_list[1] = pet2;

    Owner owner2;
    Pet pet3("Tweety", Species::BIRD, 20, 50, 65);
    Pet pet4("Nemo", Species::FISH, 10, 90, 60);
    owner2.m_pet_list = new Pet[2];
    owner2.m_num_of_pets = 2;
    owner2.m_pet_list[0] = pet3;
    owner2.m_pet_list[1] = pet4;

    REQUIRE(owner1.transferPetTo("Buddy", owner2));
    REQUIRE(owner1.m_num_of_pets == 1);
    REQUIRE(owner2.m_num_of_pets == 3);

    REQUIRE(owner2.transferPetTo("Buddy", owner1));
    REQUIRE(owner1.m_num_of_pets == 2);
    REQUIRE(owner2.m_num_of_pets == 2);
}


TEST_CASE("Test24: isPetBelongsToOwner function - 2", "[5 points]") {
    INFO("Checking if the transferPetTo function works when the pet is in the owner's list.");
    Owner owner1;
    Pet pet1("Buddy", Species::DOG, 40, 60, 70);
    Pet pet2("Whiskers", Species::CAT, 30, 80, 75);
    owner1.m_pet_list = new Pet[2];
    owner1.m_num_of_pets = 2;
    owner1.m_pet_list[0] = pet1;
    owner1.m_pet_list[1] = pet2;

    REQUIRE(isPetBelongsToOwner(pet1, owner1));
    REQUIRE(isPetBelongsToOwner(pet2, owner1));
}

*/