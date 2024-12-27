#include "user.h"

User::User()
    : m_id(-1), m_userType(Member)
{
}

// User is a parent class for the member and librarian.
// User store the user id, name, email.
// User Type ensure the user mode librarian or member.
User::User(int id, const QString &username, const QString &password,
           const QString &fullname, const QString &email, UserType userType)
    : m_id(id),
    m_username(username),
    m_password(password),
    m_fullname(fullname),
    m_email(email),
    m_userType(userType)
{
}

int User::id() const { return m_id; }
QString User::username() const { return m_username; }
QString User::password() const { return m_password; }
QString User::fullname() const { return m_fullname; }
QString User::email() const { return m_email; }
User::UserType User::userType() const { return m_userType; }

void User::setId(int id) { m_id = id; }
void User::setUsername(const QString &username) { m_username = username; }
void User::setPassword(const QString &password) { m_password = password; }
void User::setFullname(const QString &fullname) { m_fullname = fullname; }
void User::setEmail(const QString &email) { m_email = email; }
void User::setUserType(UserType userType) { m_userType = userType; }
