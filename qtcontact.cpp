#include "qtcontact.h"
#include <QDebug>
#include <QRegularExpression>
#include <algorithm>

// Конструктор для QtPhone
QtContact::QtPhone::QtPhone(const QString& number, QtPhoneType type)
    : number(number), type(type) {}

// Конструктор по умолчанию
QtContact::QtContact() : check(false) {
    Name = "";
    Surname = "";
    MiddleName = "";
    Email = "";
    Adress = "";
    DateOfBirth = QDate();
}

// Основной конструктор
QtContact::QtContact(const QString& name, const QString& surname,
                     const QString& email, const QString& phone,
                     QtPhoneType type) : check(true) {

    qDebug() << "\nCreating contact:";
    qDebug() << "Name: '" << name << "' - " << (checkName(name) ? "OK" : "INVALID FORMAT");
    qDebug() << "Surname: '" << surname << "' - " << (checkName(surname) ? "OK" : "INVALID FORMAT");
    qDebug() << "Email: '" << email << "' - " << (checkEmail(email) ? "OK" : "INVALID FORMAT");
    qDebug() << "Phone: '" << phone << "' - " << (CheckPhone(phone) ? "OK" : "INVALID FORMAT");

    if (!setName(name)) {
        qDebug() << "ERROR: Invalid name!";
        check = false;
    }
    if (!setSurname(surname)) {
        qDebug() << "ERROR: Invalid surname!";
        check = false;
    }
    if (!setEmail(email)) {
        qDebug() << "ERROR: Invalid email!";
        check = false;
    }
    if (!addNumber(phone, type)) {
        qDebug() << "ERROR: Invalid phone!";
        check = false;
    }

    MiddleName = "";
    Adress = "";
    DateOfBirth = QDate();

    qDebug() << "[DEBUG] Result: " << (check ? "SUCCESS" : "FAILURE");
}

// Геттеры (ВСЕ ДОЛЖНЫ БЫТЬ РЕАЛИЗОВАНЫ!)

QString QtContact::getName() const {
    return Name;
}

QString QtContact::getSurname() const {
    return Surname;
}

QString QtContact::getEmail() const {
    return Email;
}

QString QtContact::getMiddleName() const {
    return MiddleName;
}

QString QtContact::getAdress() const {
    return Adress;
}

QDate QtContact::getDateOfBirth() const {
    return DateOfBirth;
}

bool QtContact::getCheck() const {
    return check;
}

QVector<QPair<QString, QString>> QtContact::getAllPhones() const {
    QVector<QPair<QString, QString>> result;
    for (const auto& phone : Phones) {
        result.append(qMakePair(phone.number, QtPhoneTypeToString(phone.type)));
    }
    return result;
}

QVector<QString> QtContact::getPhoneByType(QtPhoneType t) const {
    QVector<QString> result;
    for (const auto& phone : Phones) {
        if (phone.type == t) {
            result.append(phone.number);
        }
    }
    return result;
}

bool QtContact::addNumber(const QString& phone, QtPhoneType type) {
    if (CheckPhone(phone)) {
        QString upd_phone = normPhone(phone);
        Phones.append(QtPhone(upd_phone, type));
        return true;
    }
    return false;
}

// Сеттеры

bool QtContact::setName(const QString& name) {
    if (checkName(name)) {
        Name = normName(name);
        return true;
    }
    return false;
}

bool QtContact::setSurname(const QString& surname) {
    if (checkName(surname)) {
        Surname = normName(surname);
        return true;
    }
    return false;
}

bool QtContact::setMiddleName(const QString& middlename) {
    if (middlename.isEmpty() || checkName(middlename)) {
        MiddleName = normName(middlename);
        return true;
    }
    return false;
}

bool QtContact::setEmail(const QString& email) {
    if (checkEmail(email)) {
        Email = normEmail(email);
        return true;
    }
    return false;
}

bool QtContact::setAdress(const QString& adress) {
    Adress = adress;
    return true;
}

bool QtContact::setDateOfBirth(const QDate& date) {
    if (checkDateOfBirth(date)) {
        DateOfBirth = date;
        return true;
    }
    return false;
}

// Преобразование типа телефона в строку
QString QtContact::QtPhoneTypeToString(QtPhoneType t) const {
    switch (t) {
    case QtPhoneType::work: return "work";
    case QtPhoneType::home: return "home";
    case QtPhoneType::official: return "official";
    default: return "unknown";
    }
}

// Валидация имени
bool QtContact::checkName(const QString& name) {
    if (name.isEmpty()) {
        return false;
    }
    QString trimmed = name.trimmed();
    if (trimmed.isEmpty()) {
        return false;
    }
    if (!Check_Letter(trimmed[0])) {
        return false;
    }
    if (trimmed.back() == '-') {
        return false;
    }
    for (QChar c : trimmed) {
        if (!(Check_Letter(c) || c == '-' || c == ' ')) {
            return false;
        }
    }
    return true;
}

// Валидация email
bool QtContact::checkEmail(const QString& e) {
    QString email = removeSpace(e);
    if (email.isEmpty() || email.length() > 100) return false;

    int dog = email.indexOf('@');
    if (dog == -1 || dog == 0 || dog == email.length() - 1) {
        return false;
    }

    // Должен быть ровно один @
    if (email.count('@') != 1) return false;

    QString username = email.left(dog);
    QString domain = email.mid(dog + 1);

    // Базовые проверки
    if (username.isEmpty() || domain.isEmpty()) return false;
    if (username.contains("..") || domain.contains("..")) return false;

    // Проверка домена
    if (!domain.contains('.')) return false;
    if (domain.front() == '.' || domain.back() == '.') return false;

    // Простая проверка допустимых символов
    for (QChar c : email) {
        if (!(c.isLetterOrNumber() || c == '.' || c == '-' || c == '_' || c == '@')) {
            return false;
        }
    }
    return true;
}

// Валидация даты рождения
bool QtContact::checkDateOfBirth(const QDate& date) {
    if (!date.isValid()) return false;

    QDate currentDate = QDate::currentDate();
    if (date > currentDate) return false;

    if (date.year() < 1900 || date.year() > 2100) return false;

    return true;
}

// Валидация телефона
bool QtContact::CheckPhone(const QString& ph) {
    if (ph.isEmpty()) return false;
    if (ph[0] != '+' && ph[0] != '8') {
        return false;
    }

    QString clean;
    for (QChar c : ph) {
        if (c == ' ' || c == '-' || c == '(' || c == ')' || c == '+') continue;
        clean.append(c);
    }

    if (clean.isEmpty()) return false;

    QChar first = clean[0];
    if (ph[0] == '+') {
        if (first != '7') return false;
    } else {
        if (first != '8') return false;
    }

    // Проверяем длину (11 цифр для России)
    QString digitsOnly;
    for (QChar c : clean) {
        if (c.isDigit()) digitsOnly.append(c);
    }

    return digitsOnly.length() == 11;
}

// Нормализация имени
QString QtContact::normName(const QString& name) {
    return removeSpace(name);
}

// Нормализация email
QString QtContact::normEmail(const QString& e) {
    return removeSpace(e);
}

// Нормализация телефона
QString QtContact::normPhone(const QString& ph) {
    QString result;
    for (QChar a : ph) {
        if (a.isDigit() || a == '+') {
            result.append(a);
        }
    }
    if (result.length() == 11 && result[0] == '8') {
        result = "+7" + result.mid(1);
    }
    return result;
}

// Удаление пробелов
QString QtContact::removeSpace(const QString& s) {
    return s.trimmed();
}

// Вспомогательные функции
bool QtContact::Check_Letter(QChar a) {
    return a.isLetter();
}

bool QtContact::Check_English_Letter(QChar a) {
    return (a >= 'A' && a <= 'Z') || (a >= 'a' && a <= 'z');
}

bool QtContact::Check_Digit(QChar a) {
    return a.isDigit();
}

int QtContact::day_quantity(int m, int y) {
    QDate date(y, m, 1);
    return date.daysInMonth();
}
