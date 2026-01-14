#ifndef QTFILE_H
#define QTFILE_H

#include "qtcontact.h"
#include <QString>
#include <QVector>
#include <QFile>

class QtFile {
private:
    QVector<QtContact> contacts;
    QString filename;

public:
    size_t GetCount() const { return contacts.size(); }
    QtFile();
    QtFile(const QString& file);
    bool Add(const QtContact& contact);
    bool Delete(const QString& name, const QString& surname);
    bool SaveFile() const;
    bool LoadFile();
    void SortBySurname();
    QVector<QtContact> Search(const QString& name);
    QVector<QtContact> ALLContacts() const;
    void ShowALL() const;

private:
    QtContact ContactFromString(const QString& line) const;
    QString ContactToString(const QtContact& contact) const;
};

#endif // QTFILE_H
