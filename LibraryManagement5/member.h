#ifndef MEMBER_H
#define MEMBER_H

#include "user.h"

// Member is a child class of User Class.
// Member class extends from the User class.
class Member : public User
{
public:
    Member();
    Member(int id, const QString &username, const QString &password,
           const QString &fullname, const QString &email);


};

#endif // MEMBER_H
