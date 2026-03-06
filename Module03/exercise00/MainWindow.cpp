#include "MainWindow.h"

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QHeaderView>
#include <QFileDialog>
#include <QMessageBox>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent) {
    buildUi();
    refreshTable();
}

void MainWindow::buildUi() {
    QWidget *central = new QWidget(this);
    setCentralWidget(central);
    setWindowTitle("Graphical Phonebook");

    m_nameEdit = new QLineEdit(this);
    m_phoneEdit = new QLineEdit(this);
    m_emailEdit = new QLineEdit(this);
    m_searchEdit = new QLineEdit(this);
    m_searchEdit->setPlaceholderText("Search by name, phone, or email");

    m_addButton = new QPushButton("Add", this);
    m_updateButton = new QPushButton("Update", this);
    m_deleteButton = new QPushButton("Delete", this);
    m_clearSearchButton = new QPushButton("Clear Search", this);
    m_saveButton = new QPushButton("Save", this);
    m_loadButton = new QPushButton("Load", this);

    m_table = new QTableWidget(this);
    m_table->setColumnCount(3);
    m_table->setHorizontalHeaderLabels({"Name", "Phone", "Email"});
    m_table->horizontalHeader()->setStretchLastSection(true);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setSelectionMode(QAbstractItemView::SingleSelection);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);

    QFormLayout *formLayout = new QFormLayout();
    formLayout->addRow("Name", m_nameEdit);
    formLayout->addRow("Phone", m_phoneEdit);
    formLayout->addRow("Email", m_emailEdit);

    QHBoxLayout *buttonRow = new QHBoxLayout();
    buttonRow->addWidget(m_addButton);
    buttonRow->addWidget(m_updateButton);
    buttonRow->addWidget(m_deleteButton);
    buttonRow->addStretch();
    buttonRow->addWidget(m_saveButton);
    buttonRow->addWidget(m_loadButton);

    QHBoxLayout *searchRow = new QHBoxLayout();
    searchRow->addWidget(m_searchEdit);
    searchRow->addWidget(m_clearSearchButton);

    QVBoxLayout *mainLayout = new QVBoxLayout(central);
    mainLayout->addLayout(formLayout);
    mainLayout->addLayout(buttonRow);
    mainLayout->addLayout(searchRow);
    mainLayout->addWidget(m_table);

    connect(m_addButton, &QPushButton::clicked, this, &MainWindow::onAddClicked);
    connect(m_updateButton, &QPushButton::clicked, this, &MainWindow::onUpdateClicked);
    connect(m_deleteButton, &QPushButton::clicked, this, &MainWindow::onDeleteClicked);
    connect(m_searchEdit, &QLineEdit::textChanged, this, &MainWindow::onSearchChanged);
    connect(m_clearSearchButton, &QPushButton::clicked, this, &MainWindow::onClearSearch);
    connect(m_saveButton, &QPushButton::clicked, this, &MainWindow::onSaveClicked);
    connect(m_loadButton, &QPushButton::clicked, this, &MainWindow::onLoadClicked);
    connect(m_table, &QTableWidget::itemSelectionChanged, this, &MainWindow::onSelectionChanged);
}

void MainWindow::refreshTable() {
    m_viewIndices = m_contacts.search(m_searchEdit->text());
    const QVector<Contact> &contacts = m_contacts.all();

    m_table->setRowCount(m_viewIndices.size());
    for (int row = 0; row < m_viewIndices.size(); ++row) {
        const Contact &c = contacts[m_viewIndices[row]];
        m_table->setItem(row, 0, new QTableWidgetItem(c.name()));
        m_table->setItem(row, 1, new QTableWidgetItem(c.phone()));
        m_table->setItem(row, 2, new QTableWidgetItem(c.email()));
    }
    m_table->resizeColumnsToContents();
}

Contact MainWindow::readForm() const {
    return Contact(
        m_nameEdit->text().trimmed(),
        m_phoneEdit->text().trimmed(),
        m_emailEdit->text().trimmed()
    );
}

bool MainWindow::validateForm(QString *errorMessage) const {
    if (m_nameEdit->text().trimmed().isEmpty()
        || m_phoneEdit->text().trimmed().isEmpty()
        || m_emailEdit->text().trimmed().isEmpty()) {
        if (errorMessage) {
            *errorMessage = "All fields are required.";
        }
        return false;
    }
    return true;
}

void MainWindow::onAddClicked() {
    QString error;
    if (!validateForm(&error)) {
        showError("Validation", error);
        return;
    }

    Contact contact = readForm();
    if (!m_contacts.add(contact)) {
        showError("Duplicate", "This contact already exists.");
        return;
    }
    
    // 입력 필드 초기화
    m_nameEdit->clear();
    m_phoneEdit->clear();
    m_emailEdit->clear();
    
    refreshTable();
}

void MainWindow::onUpdateClicked() {
    if (m_table->currentRow() < 0) {
        showError("Selection", "Select a contact to update.");
        return;
    }

    QString error;
    if (!validateForm(&error)) {
        showError("Validation", error);
        return;
    }

    const int viewRow = m_table->currentRow();
    const int actualIndex = m_viewIndices.value(viewRow, -1);
    if (actualIndex < 0) {
        showError("Selection", "Invalid selection.");
        return;
    }

    if (!m_contacts.updateAt(actualIndex, readForm())) {
        showError("Duplicate", "This contact already exists.");
        return;
    }
    refreshTable();
}

void MainWindow::onDeleteClicked() {
    if (m_table->currentRow() < 0) {
        showError("Selection", "Select a contact to delete.");
        return;
    }

    const int viewRow = m_table->currentRow();
    const int actualIndex = m_viewIndices.value(viewRow, -1);
    if (actualIndex < 0) {
        showError("Selection", "Invalid selection.");
        return;
    }

    if (!m_contacts.removeAt(actualIndex)) {
        showError("Delete", "Unable to delete contact.");
        return;
    }
    refreshTable();
}

void MainWindow::onSearchChanged(const QString &text) {
    Q_UNUSED(text);
    refreshTable();
}

void MainWindow::onClearSearch() {
    m_searchEdit->clear();
    refreshTable();
}

void MainWindow::onSaveClicked() {
    const QString filePath = QFileDialog::getSaveFileName(
        this,
        "Save Contacts",
        QString(),
        "JSON Files (*.json)"
    );
    if (filePath.isEmpty()) {
        return;
    }

    QJsonArray array;
    for (const Contact &c : m_contacts.all()) {
        array.append(c.toJson());
    }

    QJsonDocument doc(array);
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly)) {
        showError("Save", "Failed to open file for writing.");
        return;
    }
    file.write(doc.toJson());
    file.close();
    showInfo("Save", "Contacts saved successfully.");
}

void MainWindow::onLoadClicked() {
    const QString filePath = QFileDialog::getOpenFileName(
        this,
        "Load Contacts",
        QString(),
        "JSON Files (*.json)"
    );
    if (filePath.isEmpty()) {
        return;
    }

    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        showError("Load", "Failed to open file for reading.");
        return;
    }

    const QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    file.close();
    if (!doc.isArray()) {
        showError("Load", "Invalid file format.");
        return;
    }

    ContactList loaded;
    const QJsonArray array = doc.array();
    for (const QJsonValue &value : array) {
        if (!value.isObject()) {
            continue;
        }
        loaded.add(Contact::fromJson(value.toObject()));
    }

    m_contacts = loaded;
    refreshTable();
    showInfo("Load", "Contacts loaded successfully.");
}

void MainWindow::onSelectionChanged() {
    if (m_table->currentRow() < 0) {
        return;
    }

    const int viewRow = m_table->currentRow();
    const int actualIndex = m_viewIndices.value(viewRow, -1);
    if (actualIndex < 0) {
        return;
    }

    const QVector<Contact> &contacts = m_contacts.all();
    const Contact &c = contacts[actualIndex];
    m_nameEdit->setText(c.name());
    m_phoneEdit->setText(c.phone());
    m_emailEdit->setText(c.email());
}

void MainWindow::showInfo(const QString &title, const QString &message) {
    QMessageBox::information(this, title, message);
}

void MainWindow::showError(const QString &title, const QString &message) {
    QMessageBox::warning(this, title, message);
}
