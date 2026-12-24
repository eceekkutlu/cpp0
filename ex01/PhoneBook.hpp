#ifndef PHONEBOOK_HPP
#define PHONEBOOK_HPP

#include "Contact.hpp"

class PhoneBook
{
private:
    Contact contacts[8];
    int count;
    int nextIndex;

    std::string formatField(const std::string &field) const;
    bool readField(const std::string &prompt, std::string &value) const;
    void displayContact(int index) const;

public:
    PhoneBook();
    ~PhoneBook();

    void addContact();
    void searchContact() const;
};

#endif