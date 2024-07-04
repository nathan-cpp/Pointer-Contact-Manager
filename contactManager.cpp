#include <iostream>
#include <cstring>

struct Contact 
{
    char name[50];
    char phone[15];
    char email[50];
};

// Function to add a contact
void addContact(Contact** contacts, int& count) 
{
    // Allocate memory for a new contact
    Contact* newContacts = new Contact[count + 1];

    // Copy existing contacts
    for (int i = 0; i < count; ++i) 
    {
        newContacts[i] = (*contacts)[i];
    }

    // Add new contact
    std::cout << "Enter Name: ";
    std::cin.ignore();
    std::cin.getline(newContacts[count].name, 50);
    std::cout << "Enter Phone: ";
    std::cin.getline(newContacts[count].phone, 15);
    std::cout << "Enter Email: ";
    std::cin.getline(newContacts[count].email, 50);

    // Update contacts pointer
    delete[] *contacts;
    *contacts = newContacts;
    ++count;
}

// Function to display contacts
void displayContacts(const Contact* contacts, int count) {
    for (int i = 0; i < count; ++i) 
    {
        std::cout << "Contact " << (i + 1) << ":\n";
        std::cout << "Name: " << contacts[i].name << "\n";
        std::cout << "Phone: " << contacts[i].phone << "\n";
        std::cout << "Email: " << contacts[i].email << "\n\n";
    }
}

// Function to delete a contact
void deleteContact(Contact** contacts, int& count, int index) 
{
    if (index < 0 || index >= count) 
    {
        std::cout << "Invalid index!\n";
        return;
    }

    // Allocate memory for updated contacts
    Contact* newContacts = new Contact[count - 1];

    // Copy contacts, excluding the one to be deleted
    for (int i = 0, j = 0; i < count; ++i) 
    {
        if (i != index) 
        {
            newContacts[j++] = (*contacts)[i];
        }
    }

    // Update contacts pointer
    delete[] *contacts;
    *contacts = newContacts;
    --count;
}

int main() {
    Contact* contacts = nullptr;
    int count = 0;

    while (true) 
    {
        std::cout << "1. Add Contact\n2. Display Contacts\n3. Delete Contact\n4. Exit\n";
        std::cout << "Choose an option: ";
        int choice;
        std::cin >> choice;

        switch (choice) 
        {
        case 1:
            addContact(&contacts, count);
            break;
        case 2:
            displayContacts(contacts, count);
            break;
        case 3:
            std::cout << "Enter contact index to delete: ";
            int index;
            std::cin >> index;
            deleteContact(&contacts, count, index - 1);
            break;
        case 4:
            delete[] contacts;
            return 0;
        default:
            std::cout << "Invalid choice!\n";
        }
    }
}
