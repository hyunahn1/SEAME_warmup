#ifndef CAR_H
#define CAR_H

#include <QObject>
#include <QString>
#include <QColor>

/**
 * @class Car
 * @brief Represents a racing car in the multithreaded racing game
 * 
 * This class manages car state including position, speed, and status.
 * Thread-safe through Qt's signal/slot mechanism for cross-thread communication.
 */
class Car : public QObject
{
    Q_OBJECT

public:
    explicit Car(const QString &name, const QColor &color, QObject *parent = nullptr);

    // Accessors
    QString name() const { return m_name; }
    QColor color() const { return m_color; }
    int position() const { return m_position; }
    int speed() const { return m_speed; }
    bool isFinished() const { return m_finished; }

    // Mutators (with guard conditions to prevent infinite loops)
    void setSpeed(int speed);

signals:
    /**
     * @brief Emitted when car position changes
     * @param newPosition The new position value
     */
    void positionChanged(int newPosition);
    
    /**
     * @brief Emitted when car crosses finish line
     * @param carName Name of the finished car
     */
    void finished(const QString &carName);
    
    /**
     * @brief Emitted when car status changes
     * @param status New status description
     */
    void statusChanged(const QString &status);

public slots:
    /**
     * @brief Moves the car forward (called from worker thread)
     */
    void move();
    
    /**
     * @brief Stops the car
     */
    void stop();

    /**
     * @brief Starts or resumes the car without resetting position
     */
    void startRunning();
    
    /**
     * @brief Resets car to initial state
     */
    void reset();

private:
    QString m_name;       // Car name
    QColor m_color;       // Car color
    int m_position;       // Current position (starts at 0)
    int m_speed;          // Speed (distance per move)
    bool m_finished;      // Whether car has finished
    bool m_running;       // Whether car is currently running
};

#endif // CAR_H
