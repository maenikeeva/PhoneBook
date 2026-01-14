#include "qtcontactbook.h"
#include <QObject>
#include <QFile>
#include <QTextStream>
#include <QDate>
#include <QTime>
#include <string>
#include <iostream>
QTContactBook::QTContactBook(Qobject* parent) : QObject(parent), book(new Book("phonebook.txt"))
{

}
