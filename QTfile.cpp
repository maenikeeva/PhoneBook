#include "qtfile.h"
#include <QDebug>
#include <QTextStream>
#include <algorithm>

// Конструктор по умолчанию
QtFile::QtFile() : filename("phonebook.txt") {
    LoadFile();
}

// Конструктор с именем файла
QtFile::QtFile(const QString& file) : filename(file) {
    LoadFile();
}

// Добавить контакт
bool QtFile::Add(const QtContact& contact) {
    if (!contact.getCheck()) {
        qDebug() << "INVALID DATA!";
        return false;
    }
    contacts.append(contact);
    SaveFile();
    qDebug() << "CONTACT ADDED";
    return true;
}

// Удалить контакт
bool QtFile::Delete(const QString& name, const QString& surname) {
    auto it = std::remove_if(contacts.begin(), contacts.end(),
        [&](const QtContact& c) {
            return c.getName() == name && c.getSurname() == surname;
        });

    if (it != contacts.end()) {
        contacts.erase(it, contacts.end());
        SaveFile();
        qDebug() << "CONTACT DELETED!";
        return true;
    }
    qDebug() << "CONTACT NOT FOUND!";
    return false;
}

// Сохранить в файл
bool QtFile::SaveFile() const {
    QFile file(filename);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
        qDebug() << "Error: Cannot open file '" << filename << "' for writing!";
        return false;
    }

    QTextStream out(&file);
    out.setCodec("UTF-8");

    int savedCount = 0;
    for (const auto& contact : contacts) {
        QString line = ContactToString(contact);
        out << line << '\n';
        if (out.status() != QTextStream::Ok) {
            qDebug() << "Write error!";
            file.close();
            return false;
        }
        savedCount++;
    }
    file.close();

    qDebug() << "Saved contacts:" << savedCount;
    return true;
}

// Загрузить из файла
bool QtFile::LoadFile() {
    QFile file(filename);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "File not found. Will create new on save.";
        contacts.clear();
        return true;
    }

    contacts.clear();
    QTextStream in(&file);
    in.setCodec("UTF-8");

    int count = 0;

    while (!in.atEnd()) {
        QString line = in.readLine();
        if (!line.isEmpty()) {
            QtContact contact = ContactFromString(line);
            if (contact.getCheck()) {
                contacts.append(contact);
                count++;
            }
        }
    }

    file.close();
    qDebug() << "Loaded contacts:" << count;
    return true;
}

// Поиск контактов
QVector<QtContact> QtFile::Search(const QString& n) {
    QVector<QtContact> result;
    for (const auto& contact : contacts) {
        if (contact.getName().contains(n) ||
            contact.getSurname().contains(n) ||
            contact.getEmail().contains(n)) {
            result.append(contact);
        }
    }
    return result;
}

// Все контакты
QVector<QtContact> QtFile::ALLContacts() const {
    return contacts;
}

// Показать все
void QtFile::ShowALL() const {
    qDebug() << "Total contacts:" << contacts.size();
    if (contacts.isEmpty()) {
        qDebug() << "NO CONTACTS";
        return;
    }

    qDebug() << "ALL CONTACTS:";
    for (int i = 0; i < contacts.size(); ++i) {
        const auto& contact = contacts[i];
        qDebug() << i + 1 << ")" << contact.getSurname() << contact.getName()
                 << contact.getMiddleName() << "-" << contact.getEmail();

        auto phones = contact.getAllPhones();
        for (const auto& phone : phones) {
            qDebug() << "   " << phone.second << ":" << phone.first;
        }
        qDebug() << "   Address:" << contact.getAdress();
        qDebug() << "   Birth Date:" << contact.getDateOfBirth().toString("dd.MM.yyyy");
        qDebug() << "---";
    }
}

// Контакт в строку
QString QtFile::ContactToString(const QtContact& contact) const {
    QStringList parts;
    parts << contact.getName()
          << contact.getSurname()
          << contact.getMiddleName()
          << contact.getEmail()
          << contact.getAdress()
          << contact.getDateOfBirth().toString("dd.MM.yyyy");

    auto phones = contact.getAllPhones();
    QStringList phoneEntries;
    for (const auto& phone : phones) {
        phoneEntries << phone.first + ":" + phone.second;
    }

    parts << phoneEntries.join(";");
    return parts.join("|");
}

// Строка в контакт
QtContact QtFile::ContactFromString(const QString& line) const {
    QStringList parts = line.split("|");
    if (parts.size() < 7) {
        return QtContact("", "", "", "", QtPhoneType::work);
    }

    QString name = parts[0];
    QString surname = parts[1];
    QString middlename = parts[2];
    QString email = parts[3];
    QString address = parts[4];
    QDate date = QDate::fromString(parts[5], "dd.MM.yyyy");
    QString phonesStr = parts[6];

    QString firstPhone = "";
    QtPhoneType firstType = QtPhoneType::work;

    if (!phonesStr.isEmpty()) {
        QStringList phoneEntries = phonesStr.split(";");
        if (!phoneEntries.isEmpty()) {
            QString firstPhoneEntry = phoneEntries[0];
            int colonPos = firstPhoneEntry.indexOf(':');
            if (colonPos != -1) {
                firstPhone = firstPhoneEntry.left(colonPos);
                QString typeStr = firstPhoneEntry.mid(colonPos + 1);

                if (typeStr == "home") firstType = QtPhoneType::home;
                else if (typeStr == "official") firstType = QtPhoneType::official;
            } else {
                firstPhone = firstPhoneEntry;
            }
        }
    }

    QtContact contact(name, surname, email, firstPhone, firstType);
    contact.setMiddleName(middlename);
    contact.setAdress(address);
    contact.setDateOfBirth(date);

    // Добавляем остальные телефоны
    if (!phonesStr.isEmpty()) {
        QStringList phoneEntries = phonesStr.split(";");
        for (int i = 1; i < phoneEntries.size(); ++i) {
            QString entry = phoneEntries[i];
            int colonPos = entry.indexOf(':');
            if (colonPos != -1) {
                QString phone = entry.left(colonPos);
                QString typeStr = entry.mid(colonPos + 1);

                QtPhoneType type = QtPhoneType::work;
                if (typeStr == "home") type = QtPhoneType::home;
                else if (typeStr == "official") type = QtPhoneType::official;

                contact.addNumber(phone, type);
            }
        }
    }

    return contact;
}

// Сортировка по фамилии
void QtFile::SortBySurname() {
    int n = contacts.size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            QString s1 = contacts[j].getSurname();
            QString s2 = contacts[j + 1].getSurname();
            if (s1 > s2) {
                QtContact t = contacts[j];
                contacts[j] = contacts[j + 1];
                contacts[j + 1] = t;
            }
        }
    }
    qDebug() << "Sorted contacts:";
}

