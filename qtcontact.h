#ifndef QTCONTACT_H
#define QTCONTACT_H

#include <QString>
#include <QVector>
#include <QDate>
#include <QMetaType>

enum class QtPhoneType {
    work,
    home,
    official
};

class QtContact {
private:
    QString Name;
    QString MiddleName;
    QString Surname;
    QString Adress;
    QDate DateOfBirth;
    QString Email;

    struct QtPhone {
        QString number;
        QtPhoneType type;
        QtPhone(const QString& number, QtPhoneType type);
    };

    QVector<QtPhone> Phones;
    bool check;

public:
    QtContact();
    QtContact(const QString& name, const QString& surname,
              const QString& email, const QString& phone,
              QtPhoneType type = QtPhoneType::work);

    // getters
    QString getName() const;
    QString getSurname() const;
    QString getEmail() const;
    QString getMiddleName() const;
    QString getAdress() const;
    QDate getDateOfBirth() const;
    bool getCheck() const;
    QVector<QPair<QString, QString>> getAllPhones() const;
    QVector<QString> getPhoneByType(QtPhoneType t) const;
    bool addNumber(const QString& phone, QtPhoneType type = QtPhoneType::work);

    // setters
    bool setName(const QString& name);
    bool setSurname(const QString& surname);
    bool setMiddleName(const QString& middlename);
    bool setEmail(const QString& email);
    bool setAdress(const QString& adress);
    bool setDateOfBirth(const QDate& date);

private:
    QString QtPhoneTypeToString(QtPhoneType t) const;

    // validation
    static bool checkName(const QString& name);
    static bool checkEmail(const QString& e);
    static bool checkDateOfBirth(const QDate& date);
    static bool CheckPhone(const QString& ph);

    // formatting
    static QString normName(const QString& name);
    static QString normEmail(const QString& e);
    static QString normPhone(const QString& ph);
    static QString removeSpace(const QString& s);

    // helper methods
    static bool Check_Letter(QChar a);
    static bool Check_English_Letter(QChar a);
    static bool Check_Digit(QChar a);
    static int day_quantity(int m, int y);
};

Q_DECLARE_METATYPE(QtContact)

#endif // QTCONTACT_H
