// Reconstruction (retail 1.000), Starsiege-only, PART 1 of joinDelegate.cpp (retail 0x535400-0x535478: the AddressBook constructor and destructor;
// 118 B, no literal data). The whole file (every function of the join screen, bounds evidence, layout and names) is joinDelegate.cpp / joinDelegate_p.h.
#include <string.h>
#include <stdio.h>
#include "joinDelegate_p.h"

// 0x535400
SimGui::AddressBook::AddressBook() : ip(5), modem(5), ipx(5)
{
}

// 0x53542c
SimGui::AddressBook::~AddressBook()
{
   clearAll();
}

