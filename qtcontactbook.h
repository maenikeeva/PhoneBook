#ifndef QTCONTACTBOOK_H
#define QTCONTACTBOOK_H

#include <QObject>
#include <QString>
#include <QVector>
#include <QPair>
#include <QStringList>

#include "CONTACT.h"
#include "FILE.h"

class QTContactBook : public QObject
{
    Q_OBJECT
public:
    QTContactBook();
    ~QTContactBook();

    bool addContact(const QString& name, const QString& surname, const QString& email, const QString& phone);
    QVector<QStringList> getContactsTable() const;
    bool deleteContact(const QString& name, const QString& surname);
    QVector<QString> searchContacts(const QString& text) const;
    void sort();
    bool save(const QString& file);
    bool load(const QString& file);

    static bool chechName(const QString& name);
    static bool checkEmail(const QString& email);
    static bool checkPhone(const QString& phone);
    static bool checkDate(const QString& date);

signals:
    void dataChanged();
private:
    Book* book;

    static string toSTD(const QString& str);
    static QString toQString(const string& str);
    static QStringList TableRow(const Contact& contact);
};

#endif // QTCONTACTBOOK_H
