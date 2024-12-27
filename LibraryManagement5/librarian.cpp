#include "librarian.h"

Librarian::Librarian()
    : User()
{
    setUserType(User::Librarian);
}

// Librarian is the child of the User class.
// Librarian user type is a Admin.
// Librarian user will add the new book into db.
Librarian::Librarian(int id, const QString &username, const QString &password,
                     const QString &fullname, const QString &email)
    : User(id, username, password, fullname, email, User::Librarian)
{
}
