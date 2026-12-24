#include "PhoneBook.hpp"
#include <iostream>
#include <iomanip>
#include <sstream>

PhoneBook::PhoneBook() : count(0), nextIndex(0)
{
}

PhoneBook::~PhoneBook()
{
}

bool PhoneBook::readField(
    const std::string &prompt,
    std::string &value) const
{
    while (true)
    {
        std::cout << prompt;

        if (!std::getline(std::cin, value))
            return false;

        if (value.find_first_not_of(" \t\r\n\v\f")
            != std::string::npos)
            return true;

        std::cout << "Field cannot be empty."
                  << std::endl;
    }
}

void PhoneBook::addContact()
{
    std::string first;
    std::string last;
    std::string nick;
    std::string phone;
    std::string secret;

    if (!readField("First name: ", first)
        || !readField("Last name: ", last)
        || !readField("Nickname: ", nick)
        || !readField("Phone number: ", phone)
        || !readField("Darkest secret: ", secret))
        return;

    contacts[nextIndex].setFirstName(first);
    contacts[nextIndex].setLastName(last);
    contacts[nextIndex].setNickname(nick);
    contacts[nextIndex].setPhoneNumber(phone);
    contacts[nextIndex].setDarkestSecret(secret);

    nextIndex = (nextIndex + 1) % 8;

    if (count < 8)
        count++;

    std::cout << "Contact added successfully!"
              << std::endl;
}

std::string PhoneBook::formatField(
    const std::string &field) const
{
    if (field.length() > 10)
        return field.substr(0, 9) + ".";

    return field;
}

void PhoneBook::displayContact(int index) const
{
    std::cout << "First name: "
              << contacts[index].getFirstName()
              << std::endl;

    std::cout << "Last name: "
              << contacts[index].getLastName()
              << std::endl;

    std::cout << "Nickname: "
              << contacts[index].getNickname()
              << std::endl;

    std::cout << "Phone number: "
              << contacts[index].getPhoneNumber()
              << std::endl;

    std::cout << "Darkest secret: "
              << contacts[index].getDarkestSecret()
              << std::endl;
}

void PhoneBook::searchContact() const
{
    if (count == 0)
    {
        std::cout << "PhoneBook is empty."
                  << std::endl;
        return;
    }

    std::cout << std::right
              << std::setw(10) << "Index" << "|"
              << std::setw(10) << "First Name" << "|"
              << std::setw(10) << "Last Name" << "|"
              << std::setw(10) << "Nickname"
              << std::endl;

    int i = 0;

    while (i < count)
    {
        std::cout << std::setw(10) << i << "|"
                  << std::setw(10)
                  << formatField(contacts[i].getFirstName())
                  << "|"
                  << std::setw(10)
                  << formatField(contacts[i].getLastName())
                  << "|"
                  << std::setw(10)
                  << formatField(contacts[i].getNickname())
                  << std::endl;

        i++;
    }

    std::string input;
    int index;
    char extra;

    std::cout << "Enter index: ";

    if (!std::getline(std::cin, input))
        return;

    std::istringstream stream(input);

    if (!(stream >> index) || (stream >> extra)
        || index < 0 || index >= count)
    {
        std::cout << "Invalid index." << std::endl;
        return;
    }

    displayContact(index);
}