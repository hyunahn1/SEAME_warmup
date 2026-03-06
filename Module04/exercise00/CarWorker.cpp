#include "CarWorker.h"
#include <QThread>
#include <QDebug>

CarWorker::CarWorker(Car *car, RaceTrack *track, QMutex *mutex, QObject *parent)
    : QObject(parent)
    , m_car(car)
    , m_track(track)
    , m_mutex(mutex)
    , m_running(false)
{
    qDebug() << "CarWorker created for" << m_car->name();
}

void CarWorker::run()
{
    qDebug() << "CarWorker starting for" << m_car->name();
    m_running = true;
    
    // Start or resume without resetting position
    m_car->startRunning();
    
    // 결승선에 도달할 때까지 반복
    while (m_running && m_car->position() < m_track->finishLine()) {
        
        // ===== 뮤텍스로 동기화! (핵심!) =====
        m_mutex->lock();
        
        // 자동차 이동
        m_car->move();
        
        // 결승선 체크
        if (m_car->position() >= m_track->finishLine()) {
            qDebug() << m_car->name() << "FINISHED at position" << m_car->position();
            emit carFinished(m_car->name());
            m_car->stop();
            m_mutex->unlock();
            break;
        }
        
        m_mutex->unlock();
        // ===== 뮤텍스 해제 =====
        
        // 속도 조절 (10ms 대기)
        QThread::msleep(50);  // 50ms = 초당 20번 업데이트
    }
    
    qDebug() << "CarWorker finished for" << m_car->name();
    emit finished();
}

void CarWorker::stop()
{
    m_running = false;
    
    // Safely stop car if pointer is valid
    if (m_car) {
        qDebug() << "Stopping" << m_car->name();
        m_car->stop();
    } else {
        qDebug() << "CarWorker::stop() - car pointer is null";
    }
}
