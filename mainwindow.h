#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QRadioButton>
#include <QDateEdit>
#include <QLabel>
#include <QComboBox>
#include "QTfile.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onAddContact();
    void onDeleteContact();
    void onSortBySurname();
    void onSaveToFile();
    void onLoadFromFile();
    void onExportTXT();

    void onSearchTextChanged();
    void onFilterChanged();

private:
    QTableWidget *table;
    QLineEdit *searchEdit;
    QPushButton *addButton;
    QPushButton *deleteButton;
    QPushButton *sortButton;
    QPushButton *saveButton;
    QPushButton *loadButton;
    QPushButton *exportButton;

    QRadioButton *allRadio;
    QRadioButton *workRadio;
    QRadioButton *homeRadio;
    QRadioButton *officialRadio;

    QLabel *contactsCountLabel;

    QtFile phoneBook;

    QWidget* createLeftPanel();
    QWidget* createRightPanel();
    void refreshTable();
};

#endif // MAINWINDOW_H
