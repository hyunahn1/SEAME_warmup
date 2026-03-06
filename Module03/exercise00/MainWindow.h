#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLineEdit>
#include <QPushButton>
#include <QTableWidget>
#include <QVector>

#include "ContactList.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void onAddClicked();
    void onUpdateClicked();
    void onDeleteClicked();
    void onSearchChanged(const QString &text);
    void onClearSearch();
    void onSaveClicked();
    void onLoadClicked();
    void onSelectionChanged();

private:
    void buildUi();
    void refreshTable();
    Contact readForm() const;
    bool validateForm(QString *errorMessage) const;
    void showInfo(const QString &title, const QString &message);
    void showError(const QString &title, const QString &message);

    ContactList m_contacts;
    QVector<int> m_viewIndices;

    QLineEdit *m_nameEdit = nullptr;
    QLineEdit *m_phoneEdit = nullptr;
    QLineEdit *m_emailEdit = nullptr;
    QLineEdit *m_searchEdit = nullptr;

    QPushButton *m_addButton = nullptr;
    QPushButton *m_updateButton = nullptr;
    QPushButton *m_deleteButton = nullptr;
    QPushButton *m_clearSearchButton = nullptr;
    QPushButton *m_saveButton = nullptr;
    QPushButton *m_loadButton = nullptr;

    QTableWidget *m_table = nullptr;
};

#endif
