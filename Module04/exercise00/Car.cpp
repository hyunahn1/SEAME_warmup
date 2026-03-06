#include "Car.h"
#include <QRandomGenerator>
#include <QDebug>

Car::Car(const QString &name, const QColor &color, QObject *parent)
    : QObject(parent)
    , m_name(name)
    , m_color(color)
    , m_position(0)
    , m_speed(5)  // 기본 속도
    , m_finished(false)
    , m_running(false)
{
    qDebug() << "Car created:" << m_name;
}

void Car::setSpeed(int speed)
{
    // Guard 조건: 같은 값이면 무시
    if (m_speed == speed) {
        return;
    }
    
    m_speed = speed;
    qDebug() << m_name << "speed changed to:" << m_speed;
}

void Car::move()
{
    // Do not move if finished or not running
    if (m_finished || !m_running) {
        return;
    }
    
    // Add random speed variation for realistic racing
    // Wider range for more exciting races
    int randomFactor = QRandomGenerator::global()->bounded(-3, 4);  // -3 to 3
    int actualSpeed = m_speed + randomFactor;
    
    // Ensure minimum speed (never go backwards or stop)
    if (actualSpeed < 1) {
        actualSpeed = 1;
    }
    
    // Update position
    m_position += actualSpeed;
    
    // Emit signal for position update
    emit positionChanged(m_position);
    
    qDebug() << m_name << "moved to position" << m_position 
             << "(speed:" << actualSpeed << ")";
}

void Car::stop()
{
    if (!m_running) {
        return;
    }
    
    m_running = false;
    emit statusChanged("Stopped");
    qDebug() << m_name << "stopped at position" << m_position;
}

void Car::startRunning()
{
    if (m_running) {
        return;
    }

    m_running = true;
    emit statusChanged("Running");
    qDebug() << m_name << "started/resumed at position" << m_position;
}

void Car::reset()
{
    m_position = 0;
    m_finished = false;
    m_running = true;
    
    emit positionChanged(0);
    emit statusChanged("Ready");
    qDebug() << m_name << "reset";
}
