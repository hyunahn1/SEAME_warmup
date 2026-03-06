#ifndef CONTACT_H
#define CONTACT_H

#include <QString>
#include <QJsonObject>

class Contact {
public:
    Contact() = default;
    Contact(QString name, QString phone, QString email);

    const QString &name() const;
    const QString &phone() const;
    const QString &email() const;

    void setName(const QString &name);
    void setPhone(const QString &phone);
    void setEmail(const QString &email);

    QJsonObject toJson() const;
    static Contact fromJson(const QJsonObject &obj);

private:
    QString m_name;
    QString m_phone;
    QString m_email;
};

#endif
