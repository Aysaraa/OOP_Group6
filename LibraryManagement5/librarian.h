#ifndef LIBRARIAN_H
#define LIBRARIAN_H

#include "user.h"

// Librarian is a child of User class.
// Librarian user will add a new book into library.db.
class Librarian : public User
{
public:
    Librarian();
    Librarian(int id, const QString &username, const QString &password,
              const QString &fullname, const QString &email);


};

#endif // LIBRARIAN_H
