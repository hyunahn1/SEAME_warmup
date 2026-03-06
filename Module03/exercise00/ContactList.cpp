#include "ContactList.h"

static QString normalize(const QString &value) {
    return value.trimmed().toLower();
}

bool ContactList::add(const Contact &contact) {
    if (isDuplicate(contact)) {
        return false;
    }
    m_contacts.push_back(contact);
    return true;
}

bool ContactList::updateAt(int index, const Contact &contact) {
    if (index < 0 || index >= m_contacts.size()) {
        return false;
    }
    if (isDuplicate(contact, index)) {
        return false;
    }
    m_contacts[index] = contact;
    return true;
}

bool ContactList::removeAt(int index) {
    if (index < 0 || index >= m_contacts.size()) {
        return false;
    }
    m_contacts.removeAt(index);
    return true;
}

const QVector<Contact> &ContactList::all() const {
    return m_contacts;
}

int ContactList::size() const {
    return m_contacts.size();
}

QVector<int> ContactList::search(const QString &query) const {
    QVector<int> results;
    const QString needle = normalize(query);
    if (needle.isEmpty()) {
        for (int i = 0; i < m_contacts.size(); ++i) {
            results.push_back(i);
        }
        return results;
    }

    for (int i = 0; i < m_contacts.size(); ++i) {
        const Contact &c = m_contacts[i];
        if (normalize(c.name()).contains(needle)
            || normalize(c.phone()).contains(needle)
            || normalize(c.email()).contains(needle)) {
            results.push_back(i);
        }
    }
    return results;
}

bool ContactList::isDuplicate(const Contact &contact, int ignoreIndex) const {
    const QString name = normalize(contact.name());
    const QString phone = normalize(contact.phone());
    const QString email = normalize(contact.email());

    for (int i = 0; i < m_contacts.size(); ++i) {
        if (i == ignoreIndex) {
            continue;
        }
        const Contact &c = m_contacts[i];
        if (normalize(c.name()) == name
            && normalize(c.phone()) == phone
            && normalize(c.email()) == email) {
            return true;
        }
    }
    return false;
}
