#include <iostream>
#include "Pet.h"
#include "Owner.h"

using std::cout;
using std::endl;

int main() {

    // ----- Create pets -----
    Pet dog("Buddy", Species::DOG, 40, 80, 70);
    Pet cat("Whiskers", Species::CAT, 60, 50, 60);
    Pet bird("Tweety", Species::BIRD, 30, 90, 80);

    // ----- Create owners -----
    Owner alice("Alice");
    Owner bob("Bob");

    // ----- Adopt pets -----
    cout << "Alice adopts Buddy: "
         << alice.adoptPet(dog) << endl;

    cout << "Alice adopts Whiskers: "
         << alice.adoptPet(cat) << endl;

    // Duplicate name test
    cout << "Alice adopts Buddy again (should fail): "
         << alice.adoptPet(dog) << endl;

    // ----- Pet count -----
    cout << "Alice pet count: "
         << alice.getPetCount() << endl;

    // ----- Transfer pet -----
    cout << "Transfer Whiskers to Bob: "
         << alice.transferPetTo("Whiskers", bob) << endl;

    cout << "Alice pet count after transfer: "
         << alice.getPetCount() << endl;

    cout << "Bob pet count after transfer: "
         << bob.getPetCount() << endl;

    // ----- Ownership check -----
    cout << "Does Bob own Whiskers? "
         << isPetBelongsToOwner(cat, bob) << endl;

    cout << "Does Alice own Whiskers? "
         << isPetBelongsToOwner(cat, alice) << endl;

    // ----- Remove pet -----
    cout << "Bob removes Whiskers: "
         << bob.removePet("Whiskers") << endl;

    cout << "Bob pet count after removal: "
         << bob.getPetCount() << endl;

    // ----- Copy constructor test -----
    Owner aliceCopy(alice);
    cout << "Alice copy pet count: "
         << aliceCopy.getPetCount() << endl;

    // ----- Pet actions -----
    dog.feed();
    dog.play();
    dog.rest();

    cout << "Buddy well-being score: "
         << dog.getWellBeingScore() << endl;

    return 0;
}
