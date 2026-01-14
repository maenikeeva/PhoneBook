#include "mainwindow.h"
#include "qtcontact.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMenu>
#include <QMessageBox>
#include <QFileDialog>
#include <QHeaderView>
#include <QAction>
#include <QTextStream>
#include <QFormLayout>
#include <QDialogButtonBox>
#include <QApplication>
#include <QClipboard>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , phoneBook("phonebook.txt")
{
    setWindowTitle("Phone Book");
    setMinimumSize(1200, 700);

    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QHBoxLayout *mainLayout = new QHBoxLayout(centralWidget);
    mainLayout->setSpacing(0);
    mainLayout->setContentsMargins(0, 0, 0, 0);

    QWidget *leftPanel = createLeftPanel();
    mainLayout->addWidget(leftPanel, 1);

    QWidget *rightPanel = createRightPanel();
    mainLayout->addWidget(rightPanel, 3);

    refreshTable();
}

MainWindow::~MainWindow()
{
}

QWidget* MainWindow::createLeftPanel()
{
    QWidget *panel = new QWidget();
    panel->setStyleSheet("background-color: #f5f5f5; border-right: 1px solid #ddd;");

    QVBoxLayout *layout = new QVBoxLayout(panel);
    layout->setSpacing(10);
    layout->setContentsMargins(15, 15, 15, 15);

    QLabel *titleLabel = new QLabel("PHONE BOOK");
    titleLabel->setStyleSheet("font-size: 24px; font-weight: bold; color: #333; margin-bottom: 20px;");
    titleLabel->setAlignment(Qt::AlignCenter);
    layout->addWidget(titleLabel);

    QLabel *searchLabel = new QLabel("Search by surname");
    searchLabel->setStyleSheet("font-weight: bold; margin-top: 10px;");
    layout->addWidget(searchLabel);

    searchEdit = new QLineEdit();
    searchEdit->setPlaceholderText("Enter surname...");
    searchEdit->setClearButtonEnabled(true);
    searchEdit->setMinimumHeight(35);
    layout->addWidget(searchEdit);

    // Search button
    QPushButton *searchButton = new QPushButton("SEARCH");
    searchButton->setStyleSheet(
        "QPushButton {"
        "   background-color: #A689E1;"
        "   color: white;"
        "   padding: 12px;"
        "   border-radius: 4px;"
        "   font-weight: bold;"
        "   font-size: 24px;"
        "   margin-top: 10px;"
        "   margin-bottom: 20px;"
        "   min-height: 45px;"
        "}"
        "QPushButton:hover {"
        "   background-color: #45a049;"
        "}"
    );
    layout->addWidget(searchButton);

    // Phone type filters
    QLabel *filterLabel = new QLabel("Phone type");
    filterLabel->setStyleSheet("font-weight: bold; margin-top: 10px;");
    layout->addWidget(filterLabel);

    allRadio = new QRadioButton("All");
    workRadio = new QRadioButton("Work");
    homeRadio = new QRadioButton("Home");
    officialRadio = new QRadioButton("Official");

    allRadio->setChecked(true);

    layout->addWidget(allRadio);
    layout->addWidget(workRadio);
    layout->addWidget(homeRadio);
    layout->addWidget(officialRadio);

    // Spacer
    layout->addStretch();

    // Action buttons
    addButton = new QPushButton("[+] Add Contact");
    addButton->setStyleSheet(
        "QPushButton {"
        "   background-color: #A689E1;"
        "   color: white;"
        "   padding: 10px;"
        "   border-radius: 4px;"
        "   font-weight: bold;"
        "   margin-top: 20px;"
        "}"
        "QPushButton:hover {"
        "   background-color: #45a049;"
        "}"
    );
    layout->addWidget(addButton);

    // Connect signals
    connect(searchEdit, &QLineEdit::textChanged, this, &MainWindow::onSearchTextChanged);
    connect(searchButton, &QPushButton::clicked, this, &MainWindow::onSearchTextChanged);
    connect(allRadio, &QRadioButton::clicked, this, &MainWindow::onFilterChanged);
    connect(workRadio, &QRadioButton::clicked, this, &MainWindow::onFilterChanged);
    connect(homeRadio, &QRadioButton::clicked, this, &MainWindow::onFilterChanged);
    connect(officialRadio, &QRadioButton::clicked, this, &MainWindow::onFilterChanged);
    connect(addButton, &QPushButton::clicked, this, &MainWindow::onAddContact);

    return panel;
}

QWidget* MainWindow::createRightPanel()
{
    QWidget *panel = new QWidget();

    QVBoxLayout *layout = new QVBoxLayout(panel);
    layout->setSpacing(10);
    layout->setContentsMargins(10, 10, 10, 10);

    // Toolbar
    QWidget *toolbar = new QWidget();
    QHBoxLayout *toolbarLayout = new QHBoxLayout(toolbar);
    toolbarLayout->setContentsMargins(0, 0, 0, 0);

    contactsCountLabel = new QLabel("Contacts: 0");
    contactsCountLabel->setStyleSheet("font-weight: bold; font-size: 14px;");

    deleteButton = new QPushButton("Delete");
    sortButton = new QPushButton("Sort by surname");
    saveButton = new QPushButton("Save");
    loadButton = new QPushButton("Load");
    exportButton = new QPushButton("Export to TXT");

    QString greenButtonStyle =
        "QPushButton {"
        "   background-color: #A689E1;"
        "   color: white;"
        "   padding: 8px 12px;"
        "   border-radius: 4px;"
        "   font-weight: bold;"
        "   min-height: 35px;"
        "}"
        "QPushButton:hover {"
        "   background-color: #A689E1;"
        "}"
        "QPushButton:pressed {"
        "   background-color: #A689E1;"
        "}";

    deleteButton->setStyleSheet(greenButtonStyle);
    sortButton->setStyleSheet(greenButtonStyle);
    saveButton->setStyleSheet(greenButtonStyle);
    loadButton->setStyleSheet(greenButtonStyle);
    exportButton->setStyleSheet(greenButtonStyle);

    deleteButton->setMinimumWidth(80);
    sortButton->setMinimumWidth(130);
    saveButton->setMinimumWidth(80);
    loadButton->setMinimumWidth(80);
    exportButton->setMinimumWidth(120);

    toolbarLayout->addWidget(contactsCountLabel);
    toolbarLayout->addStretch();
    toolbarLayout->addWidget(deleteButton);
    toolbarLayout->addWidget(sortButton);
    toolbarLayout->addWidget(saveButton);
    toolbarLayout->addWidget(loadButton);
    toolbarLayout->addWidget(exportButton);

    layout->addWidget(toolbar);

    table = new QTableWidget();
    table->setColumnCount(8);

    QStringList headers;
    headers << "Name" << "Surname" << "Middle Name" << "Email" << "Phone"
            << "Type" << "Address" << "Birth Date";
    table->setHorizontalHeaderLabels(headers);


    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setAlternatingRowColors(true);

    table->setColumnWidth(0, 120);
    table->setColumnWidth(1, 120);
    table->setColumnWidth(2, 160);
    table->setColumnWidth(3, 180);
    table->setColumnWidth(4, 150);
    table->setColumnWidth(5, 80);
    table->setColumnWidth(6, 200);
    table->setColumnWidth(7, 120);

    layout->addWidget(table);

    connect(deleteButton, &QPushButton::clicked, this, &MainWindow::onDeleteContact);
    connect(sortButton, &QPushButton::clicked, this, &MainWindow::onSortBySurname);
    connect(saveButton, &QPushButton::clicked, this, &MainWindow::onSaveToFile);
    connect(loadButton, &QPushButton::clicked, this, &MainWindow::onLoadFromFile);
    connect(exportButton, &QPushButton::clicked, this, &MainWindow::onExportTXT);

    return panel;
}

void MainWindow::refreshTable()
{
    table->setRowCount(0);

    QVector<QtContact> allContacts = phoneBook.ALLContacts();


    QString searchText = searchEdit->text().trimmed().toLower();
    int phoneTypeFilter = -1; // -1 = all, 0 = work, 1 = home, 2 = official
    if (workRadio->isChecked()) phoneTypeFilter = 0;
    else if (homeRadio->isChecked()) phoneTypeFilter = 1;
    else if (officialRadio->isChecked()) phoneTypeFilter = 2;

    int displayedCount = 0;

    for (int i = 0; i < allContacts.size(); ++i) {
        const QtContact &contact = allContacts[i];


        if (!searchText.isEmpty()) {
            if (!contact.getSurname().toLower().contains(searchText)) {
                continue;
            }
        }


        if (phoneTypeFilter != -1) {
            auto phones = contact.getAllPhones();
            bool hasType = false;
            for (const auto &phone : phones) {
                if ((phoneTypeFilter == 0 && phone.second == "work") ||
                    (phoneTypeFilter == 1 && phone.second == "home") ||
                    (phoneTypeFilter == 2 && phone.second == "official")) {
                    hasType = true;
                    break;
                }
            }
            if (!hasType) continue;
        }


        int row = table->rowCount();
        table->insertRow(row);

        auto phones = contact.getAllPhones();
        QString phoneDisplay = "";
        QString phoneTypeDisplay = "";

        if (!phones.isEmpty()) {
            phoneDisplay = phones.first().first;
            phoneTypeDisplay = phones.first().second;


            for (int i = 1; i < phones.size(); i++) {
                phoneDisplay += "\n" + phones[i].first;
            }
        }

        table->setItem(row, 0, new QTableWidgetItem(contact.getName()));
        table->setItem(row, 1, new QTableWidgetItem(contact.getSurname()));
        table->setItem(row, 2, new QTableWidgetItem(contact.getMiddleName()));
        table->setItem(row, 3, new QTableWidgetItem(contact.getEmail()));
        table->setItem(row, 4, new QTableWidgetItem(phoneDisplay));
        table->setItem(row, 5, new QTableWidgetItem(phoneTypeDisplay));
        table->setItem(row, 6, new QTableWidgetItem(contact.getAdress()));
        table->setItem(row, 7, new QTableWidgetItem(
            contact.getDateOfBirth().toString("dd.MM.yyyy")));

        displayedCount++;
    }

    contactsCountLabel->setText(QString("Contacts: %1").arg(displayedCount));
}

void MainWindow::onAddContact()
{

    QDialog dialog(this);
    dialog.setWindowTitle("Add Contact");
    dialog.setMinimumWidth(450);

    QVBoxLayout *layout = new QVBoxLayout(&dialog);


    QFormLayout *formLayout = new QFormLayout();

    QLineEdit *nameEdit = new QLineEdit();
    QLineEdit *surnameEdit = new QLineEdit();
    QLineEdit *middleNameEdit = new QLineEdit();
    QLineEdit *emailEdit = new QLineEdit();
    QLineEdit *phoneEdit = new QLineEdit();
    QComboBox *typeCombo = new QComboBox();
    QLineEdit *addressEdit = new QLineEdit();
    QLineEdit *birthDateEdit = new QLineEdit();

    typeCombo->addItems(QStringList() << "work" << "home" << "official");
    birthDateEdit->setPlaceholderText("dd.mm.yyyy");

    formLayout->addRow("Name*:", nameEdit);
    formLayout->addRow("Surname*:", surnameEdit);
    formLayout->addRow("Middle Name:", middleNameEdit);
    formLayout->addRow("Email*:", emailEdit);
    formLayout->addRow("Phone*:", phoneEdit);
    formLayout->addRow("Type:", typeCombo);
    formLayout->addRow("Address:", addressEdit);
    formLayout->addRow("Birth Date (dd.mm.yyyy):", birthDateEdit);

    layout->addLayout(formLayout);


    QDialogButtonBox *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    layout->addWidget(buttons);

    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() == QDialog::Accepted) {

        if (nameEdit->text().isEmpty() || surnameEdit->text().isEmpty() ||
            emailEdit->text().isEmpty() || phoneEdit->text().isEmpty()) {
            QMessageBox::warning(this, "Error", "Please fill required fields!");
            return;
        }


        QDate birthDate = QDate::fromString(birthDateEdit->text(), "dd.MM.yyyy");
        if (!birthDate.isValid() && !birthDateEdit->text().isEmpty()) {
            QMessageBox::warning(this, "Error", "Invalid date format! Use dd.mm.yyyy");
            return;
        }


        QtPhoneType type = QtPhoneType::work;
        if (typeCombo->currentText() == "home") type = QtPhoneType::home;
        else if (typeCombo->currentText() == "official") type = QtPhoneType::official;


        QtContact contact(nameEdit->text(), surnameEdit->text(),
                         emailEdit->text(), phoneEdit->text(), type);


        contact.setMiddleName(middleNameEdit->text());
        contact.setAdress(addressEdit->text());
        if (birthDate.isValid()) {
            contact.setDateOfBirth(birthDate);
        }

        if (contact.getCheck()) {
            phoneBook.Add(contact);
            refreshTable();
            QMessageBox::information(this, "Success", "Contact added!");
        } else {
            QMessageBox::warning(this, "Error", "Invalid contact data!");
        }
    }
}

void MainWindow::onDeleteContact()
{
    int row = table->currentRow();
    if (row >= 0) {
        QString name = table->item(row, 0)->text();
        QString surname = table->item(row, 1)->text();

        QMessageBox::StandardButton reply = QMessageBox::question(
            this, "Delete",
            QString("Delete contact %1 %2?").arg(name).arg(surname),
            QMessageBox::Yes | QMessageBox::No
        );

        if (reply == QDialogButtonBox::Yes) {
            phoneBook.Delete(name, surname);
            refreshTable();
            QMessageBox::information(this, "Deleted", "Contact deleted!");
        }
    } else {
        QMessageBox::warning(this, "Error", "Select a contact to delete!");
    }
}

void MainWindow::onSortBySurname()
{
    phoneBook.SortBySurname();
    refreshTable();
    QMessageBox::information(this, "Sorted", "Sorted by surname!");
}

void MainWindow::onSaveToFile()
{
    if (phoneBook.SaveFile()) {
        QMessageBox::information(this, "Saved", "Data saved to file!");
    } else {
        QMessageBox::warning(this, "Error", "Save failed!");
    }
}

void MainWindow::onLoadFromFile()
{
    QString fileName = QFileDialog::getOpenFileName(this,
            "Load and Merge TXT File", "", "Text files (*.txt);;All files (*.*)");

        if (!fileName.isEmpty()) {

            QtFile tempBook(fileName);

            if (tempBook.LoadFile()) {

                QVector<QtContact> loadedContacts = tempBook.ALLContacts();
                int loadedCount = loadedContacts.size();
                int addedCount = 0;

                for (const auto &contact : loadedContacts) {
                    if (phoneBook.Add(contact)) {
                        addedCount++;
                    }
                }

                refreshTable();
                QMessageBox::information(this, "Loaded", QString("Loaded %1 contacts, added %2 new contacts").arg(loadedCount).arg(addedCount));
        } else {
            QMessageBox::warning(this, "Error", "Failed to load file!");
        }
    }
}

void MainWindow::onExportTXT()
{
    QString fileName = QFileDialog::getSaveFileName(this,
        "Export to TXT", "", "Text files (*.txt);;All files (*.*)");

    if (!fileName.isEmpty()) {
        QtFile exportBook(fileName);

        QVector<QtContact> contacts = phoneBook.ALLContacts();
        for (const auto &contact : contacts) {
            exportBook.Add(contact);
        }

        if (exportBook.SaveFile()) {
            QMessageBox::information(this, "Export",
                QString("Exported %1 contacts to %2").arg(contacts.size()).arg(fileName));
        } else {
            QMessageBox::warning(this, "Error", "Export failed!");
        }
    }
}

void MainWindow::onSearchTextChanged()
{
    refreshTable();
}

void MainWindow::onFilterChanged()
{
    refreshTable();
}
