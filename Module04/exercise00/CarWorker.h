#ifndef CARWORKER_H
#define CARWORKER_H

#include <QObject>
#include <QMutex>
#include "Car.h"
#include "RaceTrack.h"

/**
 * @class CarWorker
 * @brief Worker object for running car simulation in separate thread
 * 
 * Uses the moveToThread pattern (Qt recommended approach) instead of
 * inheriting from QThread. Synchronizes access to shared resources
 * using QMutex to prevent race conditions.
 */
class CarWorker : public QObject
{
    Q_OBJECT

public:
    explicit CarWorker(Car *car, RaceTrack *track, QMutex *mutex, QObject *parent = nullptr);

signals:
    /**
     * @brief Emitted when worker completes its task
     */
    void finished();
    
    /**
     * @brief Emitted when car finishes the race
     * @param carName Name of the finished car
     */
    void carFinished(const QString &carName);

public slots:
    /**
     * @brief Main execution loop (runs in separate thread)
     * Continues until car reaches finish line or is stopped
     */
    void run();
    
    /**
     * @brief Stops the worker execution
     */
    void stop();

private:
    Car *m_car;          // Car to control
    RaceTrack *m_track;  // Track information
    QMutex *m_mutex;     // Shared mutex for synchronization
    bool m_running;      // Execution flag
};

#endif // CARWORKER_H
