#ifndef CONTACTLIST_H
#define CONTACTLIST_H

#include <QVector>
#include "Contact.h"

class ContactList {
public:
    bool add(const Contact &contact);
    bool updateAt(int index, const Contact &contact);
    bool removeAt(int index);

    const QVector<Contact> &all() const;
    int size() const;

    QVector<int> search(const QString &query) const;
    bool isDuplicate(const Contact &contact, int ignoreIndex = -1) const;

private:
    QVector<Contact> m_contacts;
};

#endif
