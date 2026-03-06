#include "Contact.h"

Contact::Contact(QString name, QString phone, QString email)
    : m_name(std::move(name)),
      m_phone(std::move(phone)),
      m_email(std::move(email)) {}

const QString &Contact::name() const {
    return m_name;
}

const QString &Contact::phone() const {
    return m_phone;
}

const QString &Contact::email() const {
    return m_email;
}

void Contact::setName(const QString &name) {
    m_name = name;
}

void Contact::setPhone(const QString &phone) {
    m_phone = phone;
}

void Contact::setEmail(const QString &email) {
    m_email = email;
}

QJsonObject Contact::toJson() const {
    QJsonObject obj;
    obj["name"] = m_name;
    obj["phone"] = m_phone;
    obj["email"] = m_email;
    return obj;
}

Contact Contact::fromJson(const QJsonObject &obj) {
    return Contact(
        obj.value("name").toString(),
        obj.value("phone").toString(),
        obj.value("email").toString()
    );
}
