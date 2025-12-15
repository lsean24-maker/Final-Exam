#pragma once
#include <string>
#include <cmath>
// YOU ARE NOT ALLOWED TO ADD OTHER LIBRARIES
#include <iostream>
#include <string>
#include <cmath>

using std::string;

/* =======================
   ENUM
   ======================= */
enum class Species {
    DOG,
    CAT,
    BIRD,
    FISH
};

/* =======================
   PET CLASS
   ======================= */
class Pet {
private:
    string  m_name;
    Species m_species;
    int     m_hunger;
    int     m_energy;
    int     m_happiness;

    // Helper to clamp values between 0 and 100
    int clamp(int value) const {
        if (value < 0) return 0;
        if (value > 100) return 100;
        return value;
    }

public:
    // Default constructor
    Pet()
        : m_name("Unknown"),
          m_species(Species::DOG),
          m_hunger(50),
          m_energy(50),
          m_happiness(50) {}

    // Parameterized constructor
    Pet(const string& pet_name, Species pet_species,
        int hunger, int energy, int happiness)
        : m_name(pet_name),
          m_species(pet_species),
          m_hunger(clamp(hunger)),
          m_energy(clamp(energy)),
          m_happiness(clamp(happiness)) {}

    // Get name
    string getName() const {
        return m_name;
    }

    // Well-being score (rounded)
    int getWellBeingScore() const {
        double score = (m_energy + m_happiness + (100 - m_hunger)) / 3.0;
        return static_cast<int>(std::round(score));
    }

    // Actions
    void feed() {
        m_hunger = clamp(m_hunger - 20);
        m_happiness = clamp(m_happiness + 5);
    }

    void play() {
        m_energy = clamp(m_energy - 10);
        m_happiness = clamp(m_happiness + 15);
        m_hunger = clamp(m_hunger + 5);
    }

    void rest() {
        m_energy = clamp(m_energy + 20);
    }
};

/* =======================
   OWNER CLASS
   ======================= */
class Owner {
private:
    string m_name;
    Pet*   m_pet_list;
    int    m_num_of_pets;

public:
    // Default constructor
    Owner()
        : m_name("Unknown"),
          m_pet_list(nullptr),
          m_num_of_pets(0) {}

    // Parameterized constructor
    Owner(const string& owner_name)
        : m_name(owner_name),
          m_pet_list(nullptr),
          m_num_of_pets(0) {}

    // Copy constructor (deep copy)
    Owner(const Owner& owner)
        : m_name(owner.m_name),
          m_pet_list(nullptr),
          m_num_of_pets(owner.m_num_of_pets) {

        if (m_num_of_pets > 0) {
            m_pet_list = new Pet[m_num_of_pets];
            for (int i = 0; i < m_num_of_pets; ++i) {
                m_pet_list[i] = owner.m_pet_list[i];
            }
        }
    }

    // Destructor
    ~Owner() {
        delete[] m_pet_list;
    }

    // Get number of pets
    int getPetCount() const {
        return m_num_of_pets;
    }

    // Adopt a pet
    bool adoptPet(const Pet& pet) {
        // Check for duplicate name
        for (int i = 0; i < m_num_of_pets; ++i) {
            if (m_pet_list[i].getName() == pet.getName()) {
                return false;
            }
        }

        // Create new array
        Pet* new_list = new Pet[m_num_of_pets + 1];

        for (int i = 0; i < m_num_of_pets; ++i) {
            new_list[i] = m_pet_list[i];
        }

        new_list[m_num_of_pets] = pet;

        delete[] m_pet_list;
        m_pet_list = new_list;
        m_num_of_pets++;

        return true;
    }

    // Remove a pet
    bool removePet(const string& pet_name) {
        int index = -1;

        for (int i = 0; i < m_num_of_pets; ++i) {
            if (m_pet_list[i].getName() == pet_name) {
                index = i;
                break;
            }
        }

        if (index == -1) return false;

        Pet* new_list = nullptr;

        if (m_num_of_pets > 1) {
            new_list = new Pet[m_num_of_pets - 1];
            int j = 0;
            for (int i = 0; i < m_num_of_pets; ++i) {
                if (i != index) {
                    new_list[j++] = m_pet_list[i];
                }
            }
        }

        delete[] m_pet_list;
        m_pet_list = new_list;
        m_num_of_pets--;

        return true;
    }

    // Transfer pet to another owner
    bool transferPetTo(const string& pet_name, Owner& other_owner) {
        // Find pet
        for (int i = 0; i < m_num_of_pets; ++i) {
            if (m_pet_list[i].getName() == pet_name) {

                // Attempt adoption first
                if (!other_owner.adoptPet(m_pet_list[i])) {
                    return false;
                }

                // Remove from current owner
                removePet(pet_name);
                return true;
            }
        }
        return false;
    }

    // Friend free function access
    friend bool isPetBelongsToOwner(const Pet& pet, const Owner& owner);
};

/* =======================
   FREE FUNCTION
   ======================= */
bool isPetBelongsToOwner(const Pet& pet, const Owner& owner) {
    for (int i = 0; i < owner.m_num_of_pets; ++i) {
        if (owner.m_pet_list[i].getName() == pet.getName()) {
            return true;
        }
    }
    return false;
}

