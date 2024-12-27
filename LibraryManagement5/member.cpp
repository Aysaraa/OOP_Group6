#include "member.h"

Member::Member()
    : User()
{
    setUserType(User::Member);
}


// Member class is the child of the User class.
// Member is a special User type.
// Member will borrow book and member will not add a book.
Member::Member(int id, const QString &username, const QString &password,
               const QString &fullname, const QString &email)
    : User(id, username, password, fullname, email, User::Member)
{
}
