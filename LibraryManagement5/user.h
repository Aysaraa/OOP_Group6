#ifndef USER_H
#define USER_H

#include <QString>

// User class is a parent for the Librarian and the Member Users.
// User data will be send the database.
class User
{
public:
    enum UserType {
        Member = 0,
        Librarian = 1
    };

    User();
    User(int id, const QString &username, const QString &password,
         const QString &fullname, const QString &email, UserType userType);

    int id() const;
    QString username() const;
    QString password() const;
    QString fullname() const;
    QString email() const;
    UserType userType() const;

    void setId(int id);
    void setUsername(const QString &username);
    void setPassword(const QString &password);
    void setFullname(const QString &fullname);
    void setEmail(const QString &email);
    void setUserType(UserType userType);

private:
    int m_id;
    QString m_username;
    QString m_password;
    QString m_fullname;
    QString m_email;
    UserType m_userType;
};

#endif // USER_H
